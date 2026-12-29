# Prepare a Phona vocal line for Songz

This optional utility reads a monophonic Songz note lane and the same lyrics you enter in Phona. It uses Songz’s own score compiler to resolve the notes and Phona’s own pronunciation and timing code to plan syllables. It adds an ordinary CV lane. Songz and Phona synthesize the performance live.

## Use an existing prepared score

1. Set Phona to Lyrics, one voice and **Lyric timing → Score**. Enter the matching lyrics. Keep the pitch knob at 0 semitones for concert pitch.
2. Patch the pitch output of the written note lane into **V/OCT**. Merge the generated **phonacue** output into channel 1 and Songz **RUN** into channel 2 using Fundamental Merge. Connect its output to **GATE**. Connect Songz **RST** to Phona RESET.
3. Start Songz. Leave a pickup before the first note. With ordinary live gates, choose Classic or Connected.
4. Change pitches as usual. A separate Songz CV lane can go to EFFORT for emphasis. A gate spanning several pitches holds one vowel. Rests close the cue so Phona can finish the word.

The cue fixes the syllable position inside the text. With Phona Script it addresses the selected phrase, starting again from 1 for each phrase. On pause the gate closes. Resuming inside a syllable starts it again. A missing RUN channel or invalid address gives silence.

## Build the helpers

From this folder with a local Songz checkout and Phona’s Rust dependencies available, use the following commands. Set SONGZ to the EntangledParticles source checkout.

```sh
mkdir -p bin
c++ -std=c++17 -O2 -I"$SONGZ/src" notes.cpp -o bin/notes
(cd ../../rust && cargo build --release --example lyric_plan)
cp ../../rust/target/release/examples/lyric_plan bin/
python3 -B test_prepare.py
```

Set `PHONA_SCORE_BIN` if the two helper programs live elsewhere. The plugin works independently of these optional command-line tools.

## Make or update a cue lane

```sh
python3 -B prepare.py Source.score Lyrics.txt Singer.score --lane voice --out 3
```

Keep the written melody on the specified note lane, with a free output for the cue lane. The example above uses note outputs 1 and 2, then cue output 3. The original note gate remains available to other modules. Phona follows the written cues. At least one silent beat at the beginning is a useful starting point. The utility checks that the pickup actually fits.

- Enter one syllable for each attack. A tie written as a dash within a Songz pattern is one note. With **--carry 3,4**, notes 3 and 4 change pitch on the vowel from note 2. Note numbers count sounding notes from 1 across the unfolded form.
- **--female 1** prepares the second body. **--pitch-ms 75** sets the default pitch advance. The utility refuses conflicting lane shifts. If you change the lead, update the existing shift in the declaration too.
- The generated part sits between the BEGIN and END PHONA CUES comments. Running the utility again on the output replaces that part. Changes to pitch and EFFORT work directly. Recompute after changing the rhythm, form, words, note count, gate lengths or written tempos. The cue follows the live clock in beats. Large tempo changes can move the vowel away from the beat until you recompute.
- To change lyrics, update the text in Phona as well as the lyric file. The utility does not edit the patch. Songz reloads its matching adjacent score in a regular Rack window. Save the patch to refresh its embedded copy.
- Normal articulation uses positive voltage, compact articulation negative. The magnitude is 1 V plus the one-based syllable number divided by 1000, up to 8999 syllables. Zero closes the gate. Keep the Merge signal unscaled. Each cue carries its own address so a jump or missed cue cannot permanently shift later words.

The cue lane and the note lane are independent. Muting the pitch lane alone does not mute Phona. Use its mixer channel. Lead calculations assume Phona’s normal Lab defaults. The whole-phrase reference example is an offline listening control and is never part of the patch.

## Check English lyrics

Add `--map` to print a numbered list of notes, cues and pronunciations. A question mark calls attention to a spelling guess or a common alternate reading. Replace an individual word in the lyrics and in Phona with its IPA in square brackets. For example, use `[ɹɛd]` for the past tense of “read” and `[kloʊs]` for the adjective “close.” The same information is in Phona’s **Pronunciation** submenu. Rebuild the helper from this source before using these options.

If you enable **English diction** on Phona, add `--diction` when you prepare the score. The helper uses the same vowel releases as the module. It allows up to 300 ms for long endings such as LD or TS and can shorten the next attack when the words run together. The written vowel beats stay fixed. Rebuild the helpers if you previously used an older version.

`--stress` shortens the usable vowel time of a weak syllable by up to 15%, capped at 40 ms. It leaves held vowels, syllables with less than 80 ms of room and all pitch positions alone. The **English diction** option on Phona separately lowers the pressure of unstressed syllables. Continue to use EFFORT for your own phrasing.
