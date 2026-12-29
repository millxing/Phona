"""Make a Songz CV lane of absolute lyric cues for Phona's Score mode."""
import argparse
import os
import re
import sys
import subprocess
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent
START = "# BEGIN PHONA CUES"
END = "# END PHONA CUES"


def helper(name, text, *args):
    default = ROOT / "bin"
    path = Path(os.environ.get("PHONA_SCORE_BIN", default)) / name
    result = subprocess.run([str(path), *args], text=True, input=text, capture_output=True)
    if result.returncode:
        raise ValueError(result.stderr.strip() or f"{name} failed")
    return result.stdout.splitlines()


def original(text):
    """Only replace our own delimited block. Keep any subsequent user edits."""
    if START not in text and END not in text:
        return text
    if text.count(START) != 1 or text.count(END) != 1:
        raise ValueError("Unmatched Phona cue markers")
    a, b = text.split(START)
    if END not in b:
        raise ValueError("Phona cue markers out of order")
    return a + b.split(END)[1].lstrip("\n")


def prepare(source, lyrics, lane="voice", out=3, carry=(), female=0.0, pitch_ms=75, stress=False, diction=False):
    """carry contains one-based note numbers sung on the preceding vowel."""
    if not 0 <= pitch_ms <= 500:
        raise ValueError("Pitch lead must be between 0 and 500 ms")
    if not math.isfinite(female) or not 0 <= female <= 1:
        raise ValueError("Body must be between 0 and 1")
    source = original(source)
    rows = helper("notes", source, lane)
    meter, _, _, shift = map(float, rows[0].split())
    sections, notes = [], []
    for row in rows[1:]:
        kind, *vals = row.split()
        (sections if kind == "section" else notes).append(list(map(float, vals)))
    if not notes:
        raise ValueError("No notes in the chosen lane")
    if shift not in (0, -pitch_ms):
        raise ValueError("Remove the existing pitch shift or match it with --pitch-ms")
    if not shift and pitch_ms:
        pattern = rf"(?im)^(\s*note\s+{re.escape(lane)}\s+out\s+\d+)(?=\s|$)"
        source, count = re.subn(pattern, rf"\1 shift -{pitch_ms}", source)
        if count != 1:
            raise ValueError("Expected a single note declaration")

    def convert(t, inverse=False):
        for a, b, x, y in sections:
            if inverse:
                a, b, x, y = x, y, a, b
            if t <= b + 1e-7:
                return x + (y-x) * (t-a) / (b-a)
        raise ValueError("Cue lies past the last section")

    syllables = []
    options = ["--diction"] if diction else []
    for row in helper("lyric_plan", lyrics, str(female), *options):
        word, *values = row.split("\t")
        syllables.append((word, list(map(float, values))))
    if len(syllables) > 8999:
        raise ValueError("The maximum is 8999 syllables per selector")
    groups = []
    if any(n < 2 or n > len(notes) for n in carry):
        raise ValueError("A vowel can continue only on notes 2 through the last note")
    for i, (t, u, midi) in enumerate(notes, 1):
        if i in carry:
            groups[-1][1] = convert(u)
        else:
            groups.append([convert(t), convert(u), i])
    if len(syllables) != len(groups):
        raise ValueError(f"{len(syllables)} syllables for {len(groups)} attacks after holds. "
                         "Check words, ties and --carry. No score written.")
    cues = []
    for i, ((t, u, first), (word, values)) in enumerate(zip(groups, syllables)):
        gap = groups[i+1][0] - t if i+1 < len(groups) else float("inf")
        # Estimate one step from an 80% gate when a rest follows. Shorten
        # consonants for a fast step even if the previous cue was widely spaced.
        compact = min(gap, (u-t)/.8) < .44
        # A long final cluster can collide with the next attack even on
        # slow notes. Shorten a complex onset only if the join needs room.
        if diction and cues and values[0] >= .20 and cues[-1]["tail"] >= .22:
            room = t - values[0] - .018 - cues[-1]["beat"]
            if room < cues[-1]["tail"] + .15:
                compact = True
        onset, tail = values[2:4] if compact else values[:2]
        lead = onset + (.018 if onset > .10 else .010)
        a = t - lead
        # A pickup also leaves space for the reset pulse and the vocal tract.
        if a < .002:
            raise ValueError(f"Leave a pickup of at least {lead+.002:.3f} seconds before {word!r}")
        b = t + max(.075, u-t-min((u-t)*.40, tail*.60))
        weak = values[4] == 0
        cues.append(dict(index=i+1, word=word, start=a, stop=min(u,b), beat=t, weak=weak,
                         onset=onset, tail=tail, compact=compact, note=first))
    events = [START, f"cv phonacue out {out} start 0"]
    for i, c in enumerate(cues):
        a, b = c["start"], c["stop"]
        if i+1 < len(cues):
            nxt = cues[i+1]["start"]
            # Share a closing consonant with the next opening. Leave just over
            # the engine's 50 ms vowel minimum and a distinct gap at the gate.
            reserve = min(.095, .42*c["tail"])
            if diction and c["tail"] >= .22 and c["note"]+1 not in carry:
                # Leave room for LD and TS. Protect 140 ms of the vowel
                # when possible and keep the original release on held notes.
                room = max(0., nxt - c["beat"] - .14)
                reserve = max(reserve, min(.30, .94*c["tail"], room))
            b = min(b, nxt-reserve)
            b = min(max(b, a+c["onset"]+.058), nxt-.006)
        # Adjust the usable vowel time only after reserving the next onset.
        # Never shorten a melisma or an already abbreviated vowel.
        if stress and c["weak"] and c["note"]+1 not in carry:
            room = b - c["beat"]
            b -= min(.040, .15*max(0., room), max(0., room-.080))
        if b-a < .008:
            raise ValueError(f"Insufficient room at syllable {i+1} ({c['word']})")
        c["stop"] = b
        address = (1001+i) * (-1 if c["compact"] else 1)
        for time, mv in [(a, address), (b, 0)]:
            p = round(convert(time, True), 7)
            bar = int(p//meter)+1
            events.append(f"phonacue song bar {bar} beat {1+p%meter:.7f} = set {mv/1000:.3f}")
    events.append(END)
    text = source.rstrip()+"\n"+"\n".join(events)+"\n"
    helper("notes", text, lane)  # collision, syntax and range checks before writing
    return text, cues


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("score", type=Path)
    p.add_argument("lyrics", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("--lane", default="voice")
    p.add_argument("--out", type=int, default=3)
    p.add_argument("--carry", default="", help="Comma-separated note numbers continuing the last vowel")
    p.add_argument("--diction", action="store_true", help="Match English diction and allow time for long endings")
    p.add_argument("--stress", action="store_true", help="Give unstressed syllables a shorter release")
    p.add_argument("--map", action="store_true", help="Print each note, syllable and pronunciation")
    p.add_argument("--female", type=float, default=0.0)
    p.add_argument("--pitch-ms", type=int, default=75)
    args = p.parse_args()
    rows = []
    try:
        lyrics = args.lyrics.read_text()
        if args.map:
            for row in helper("lyric_plan", lyrics, "--map"):
                if row.startswith("!"):
                    print(row, file=sys.stderr)
                else:
                    rows.append(row)
        text, cues = prepare(args.score.read_text(), lyrics, args.lane, args.out,
                             {int(n) for n in args.carry.split(",") if n},
                             args.female, args.pitch_ms, stress=args.stress, diction=args.diction)
        if args.map:
            if len(rows) != len(cues):
                raise ValueError("Pronunciation map and cue count disagree. No score written.")
            for cue, row in zip(cues, rows):
                print(f"Gate {cue['index']:3}  Note {cue['note']:3}  {row}")
        args.output.write_text(text)
        print(f"{len(cues)} syllables. Merge Songz output {args.out} and RUN into Phona GATE.")
    except (OSError, ValueError) as exc:
        for i, row in enumerate(rows, 1):
            print(f"Syllable {i:3}  {row}", file=sys.stderr)
        p.error(str(exc))


if __name__ == "__main__":
    main()
