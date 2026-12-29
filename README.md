<h1 align="center">Phona</h1>

<p align="center">
  <b>A singing voice for VCV Rack 2. It is a physical model of the human voice, not samples.</b><br>
  Phona simulates the lungs, the vocal folds and the vocal tract in real time.<br>
  It sings vowels, sings words that you type, and can make any sound "talk".
</p>

<p align="center">
  <a href="https://github.com/millxing/Phona/releases/latest"><img src="https://img.shields.io/github/v/release/millxing/Phona?label=release&color=e8a33d" alt="Latest release"></a>
  <a href="https://github.com/millxing/Phona/releases"><img src="https://img.shields.io/github/downloads/millxing/Phona/total?color=4a90d9" alt="Downloads"></a>
  <img src="https://img.shields.io/badge/VCV%20Rack-2-333333" alt="VCV Rack 2">
  <img src="https://img.shields.io/badge/Mac%20%7C%20Windows%20%7C%20Linux-555555" alt="Mac, Windows, Linux">
  <a href="rack-plugin/LICENSE"><img src="https://img.shields.io/badge/license-MIT-3c8c5a" alt="MIT license"></a>
</p>

<p align="center">
  <img src="rack-plugin/docs/images/phona-family.png" alt="Phona Scope, Phona Script, Phona and Phona View in a VCV Rack patch">
</p>

<p align="center">
  <a href="https://github.com/millxing/Phona/releases/latest"><b>Download</b></a> ·
  <a href="https://github.com/millxing/Phona/releases/tag/v2.8.0"><b>2.8.0 community test</b></a> ·
  <a href="#quick-start"><b>Quick start</b></a> ·
  <a href="#phona-the-voice"><b>Manual</b></a> ·
  <a href="#watch-and-listen"><b>Demos</b></a>
</p>

The voice is the [Chimera vocal synthesis engine](https://github.com/jamesondh/chimera-vocal-synth)
by Jameson Hodge (MIT). Phona puts that engine in a set of Rack modules. The plugin name in Rack is
**Spunoza**.

**AI disclosure:** this plugin was vibe coded. AI agents wrote its code. See
[How Phona was made](#how-phona-was-made).

## Try the 2.8.0 prerelease

[Download the community build](https://github.com/millxing/Phona/releases/tag/v2.8.0)
for Rack 2. The stable download is still 2.5.0. See the
[quick listening test](rack-plugin/docs/testing-english.md) to compare English diction,
vowel levels and the timing of connected notes. These controls are optional.
Existing patches start with their previous settings.

## Watch and listen

<table>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="https://www.youtube.com/watch?v=2A5YPnYS_m0"><img src="https://img.youtube.com/vi/2A5YPnYS_m0/maxresdefault.jpg" alt="Live Stream: Phona Vocal Synthesizer Module, by Omri Cohen"></a><br>
      <b>Live stream: Phona Vocal Synthesizer Module</b><br>
      Omri Cohen explores Phona in a live stream.<br>
      <a href="https://www.youtube.com/watch?v=2A5YPnYS_m0">▶ Watch on YouTube</a>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="https://www.youtube.com/watch?v=kaAeIXDSNQI"><img src="https://img.youtube.com/vi/kaAeIXDSNQI/maxresdefault.jpg" alt="Phona Song #1, a demo of the VCV Rack module"></a><br>
      <b>Phona Song #1</b><br>
      A song that Phona sings in VCV Rack.<br>
      <a href="https://www.youtube.com/watch?v=kaAeIXDSNQI">▶ Watch on YouTube</a>
    </td>
  </tr>
</table>

## Contents

- [What Phona does](#what-phona-does)
- [Download and install](#download-and-install)
- [Quick start](#quick-start)
- [The modules](#the-modules)
- [Phona, the voice](#phona-the-voice)
  - [How to read the panel](#how-to-read-the-panel)
  - [Controls](#controls)
  - [Inputs and output](#inputs-and-output)
  - [Right-click menu](#right-click-menu)
- [Sing words](#sing-words)
- [Sing phonemes (IPA)](#sing-phonemes-ipa)
- [Polyphony](#polyphony)
- [Talk box](#talk-box)
- [Beatbox](#beatbox)
- [Quality and CPU](#quality-and-cpu)
- [Phona View](#phona-view)
- [Phona Scope](#phona-scope)
- [Phona Script](#phona-script)
- [Control from RackMCP](#control-from-rackmcp)
- [Patch ideas](#patch-ideas)
- [Troubleshooting](#troubleshooting)
- [Known limits](#known-limits)
- [How Phona was made](#how-phona-was-made)
- [Build from source](#build-from-source)
- [Credits and license](#credits-and-license)

## What Phona does

- **A voice made from physics.** Air pressure from the lungs moves two vocal folds. The sound goes
  through a tube with the shape of a throat, a mouth and a nose. You control the body, not a filter.
- **Words.** Type English text. Each gate sings the next syllable, with its consonants.
- **Phonemes.** Write the sounds yourself in IPA, for exact pronunciation or for other languages.
- **Four voices.** Up to 4 voices in one module, with a polyphonic output.
- **Talk box.** Send any sound into the vocal tract in place of the vocal folds.
- **Full CV control.** Almost every knob has a CV input with an attenuverter.
- **You can see the voice.** Phona View shows an animated head. Phona Scope shows the spectrum, the
  formants, the tract and the vocal folds.
- **Phrases on demand.** Phona Script holds 8 lyric phrases. A trigger or a CV chooses the phrase.
- **Live synthesis only.** Phona has no samples and no recorded audio.

```mermaid
flowchart LR
    gate(["GATE and EFFORT"]) --> lungs["Lungs<br/>air pressure"]
    voct(["V/OCT and PITCH"]) --> folds
    lungs --> folds["Vocal folds<br/>TENSION, BRIGHT, BREATHY, ROUGH, FRY"]
    ext(["EXT IN"]) --> source{"SOURCE"}
    folds --> source
    source --> tract["Vocal tract<br/>VOWEL, NASAL, LARYNX, BODY"]
    lyrics(["Lyrics"]) --> tract
    tract --> out(["OUT"])
```

## Download and install

Phona is not in the VCV Library yet. Download it from Releases.

1. Download the newest `.vcvplugin` file for your system from
   [Releases](https://github.com/millxing/Phona/releases/latest).

   | Your system | File name ends with |
   |---|---|
   | Mac with Apple Silicon (macOS 11 or later) | `mac-arm64.vcvplugin` |
   | Mac with Intel (macOS 10.12 or later) | `mac-x64.vcvplugin` |
   | Windows 10 or 11, 64-bit | `win-x64.vcvplugin` |
   | Linux x64 with glibc 2.23 or newer (for example Ubuntu 16.04+) | `lin-x64.vcvplugin` |

2. Close Rack.
3. Put the file in the Rack plugins folder:

   | Your system | Plugins folder |
   |---|---|
   | Mac (Apple Silicon) | `~/Library/Application Support/Rack2/plugins-mac-arm64/` |
   | Mac (Intel) | `~/Library/Application Support/Rack2/plugins-mac-x64/` |
   | Windows | `%LOCALAPPDATA%\Rack2\plugins-win-x64\` |
   | Linux | `~/.local/share/Rack2/plugins-lin-x64/` |

4. Start Rack. Rack unpacks the file.

Check the release notes for each build's signing status and test results.

> [!IMPORTANT]
> **If you have version 2.4.1 or older:** the plugin name changed from `Phona` to `Spunoza` in 2.5.0.
> Before you install, remove the old `Phona` folder and the old `Phona-*.vcvplugin` files from the
> plugins folder. If you keep them, Rack shows each module two times. Patches saved with 2.4.1 or
> older show the modules as missing. Add the modules again in those patches.

Windows and Linux testers: see [the tester guide](rack-plugin/docs/testing-windows-linux.md).

## Quick start

1. **Add Phona.** Right-click an empty area of the rack and type `Phona`.
2. **Connect OUT** to an Audio module. Phona sings "ah" immediately. With no cable in GATE, the voice
   sings all the time.
3. **Turn VOWEL and PITCH.** The vowel moves smoothly through I, E, A, O, U.
4. **Play notes.** Connect the V/OCT and GATE outputs of a MIDI-CV module (or a sequencer) to V/OCT
   and GATE on Phona. Now each note starts and stops the breath.
5. **Sing words.** Right-click Phona and type `twinkle twinkle little star` in the text field. Each
   note sings the next syllable.
6. **See the voice.** Put a Phona View directly next to Phona, with no gap.

> [!TIP]
> The PITCH knob starts at C3, one octave below Rack's standard. To sing exactly the notes that you
> play, set PITCH to C4.

## The modules

| Module | Width | What it does |
|---|---|---|
| [**Phona**](#phona-the-voice) | 20 HP | The voice. |
| [**Phona View**](#phona-view) | 14 HP | Animated mouth and throat. |
| [**Phona Scope**](#phona-scope) | 20 HP | Instrument display: spectrum, formants, tract, vocal folds, vowel chart. |
| [**Phona Script**](#phona-script) | 14 HP | 8 lyric phrases. A trigger or a CV chooses the phrase. |

View, Scope and Script are expanders. They have no audio cables to Phona. Put them next to Phona and
they connect automatically.

**Rules for expanders**

- The modules must touch. A gap or a module of a different plugin breaks the chain.
- You can put them on the left side, on the right side, or on both sides.
- You can put them in a chain in any order. A chain can have up to 8 expanders on each side of Phona.
- You can use more than one View or Scope, for example one View for each voice.
- The green link light at the top right of an expander comes on when it finds a Phona.

## Phona, the voice

<img src="rack-plugin/docs/images/phona-panel.png" width="420" alt="The Phona panel while it sings the syllable 'see'">

The panel has four sections. They follow the path of the sound through the body: **PITCH**,
**VOCAL TRACT**, **VOCAL FOLDS**, and **BREATH / EXTERNAL / OUT**.

Each control is one column: the name, the knob, the value, then the CV input (left) and its amount
knob (right).

### How to read the panel

| You see | It means |
|---|---|
| A plate under a knob | The value of the knob, in real units (a note, ms, Hz, cents, cm, %). |
| An **amber arc** around a knob | The knob setting. |
| A **blue arc** and a blue dot | A cable is in the CV input. The arc goes from the knob setting to the value in use now (knob + CV). The plate text also becomes blue and shows the value in use. |
| The dark plate under VOWEL | The vowel letter. In lyrics mode it shows the syllable that sings now. |
| A **greyed control** | The control has no effect now, or less effect. See the table below. |
| The light at the top right | **Green:** the voice sounds. **Red:** a voice stopped because of an error. Phona then makes new voices automatically after about one second. |

In the picture above, Phona sings the word "see" in lyrics mode. VOWEL is greyed because the text
controls the vowel. SOURCE is greyed because EXT IN has no cable. LARYNX, TENSION, BRIGHT and EFFORT
have blue marks because CV moves them.

**When controls are greyed**

| Condition | Greyed controls |
|---|---|
| Text in the lyrics field | VOWEL (and its CV). |
| No cable in EXT IN | SOURCE. |
| A cable in EXT IN, SOURCE above 0 % | The controls that act only on the vocal folds: the PITCH section, TENSION, BRIGHT, ROUGH, FRY and EFFORT. They become more grey as SOURCE goes up. They continue to act on the part of the sound that comes from the folds. |
| Beatbox mode | All controls but BODY, GATE, RESET and OUT. |

### Controls

**PITCH**

| Control | Range | Default | What it does |
|---|---|---|---|
| **PITCH** | C1 to C7, in semitones | C3 | The note that the voice sings at 0 V. |
| **FINE** | −100 to +100 cents | 0 | Fine tuning. No CV input. |
| **GLIDE** | 2 ms to 1 s | 60 ms | The time to slide from one note to the next. |
| **VIB DEPTH** | 0 to 200 cents | 0 | The depth of the vibrato. |
| **VIB RATE** | 0.5 to 12 Hz | 5.5 Hz | The speed of the vibrato. |

**VOCAL TRACT**

| Control | Range | Default | What it does |
|---|---|---|---|
| **VOWEL** | I, E, A, O, U | A | The shape of the mouth. The knob moves smoothly from one vowel to the next. It has no effect in lyrics mode. |
| **NASAL** | 0 to 100 % | 6 % | Opens the passage to the nose (the velum). High values give a nasal, humming sound. |
| **LARYNX** | −1.6 to +1.6 cm | 0 | Moves the larynx down (longer throat, darker sound) or up (shorter throat, brighter sound). |
| **BODY** | M or F | M | A male or a female body. It changes the body, not the pitch. After a change, Phona makes the voices again. This takes a moment. |

**VOCAL FOLDS**

| Control | Range | Default | What it does |
|---|---|---|---|
| **TENSION** | −0.50 to 1.50 | 0.50 | From lax folds to pressed folds. |
| **BRIGHT** | −0.50 to 1.50 | 0.25 | How sharply the folds close. More gives a brighter sound. |
| **BREATHY** | 0 to 1.50 | 0.15 | Adds air to the voice. |
| **ROUGH** | 0 to 2.00 | 0.10 | Irregular vibration: jitter, shimmer and period doubling. |
| **FRY** | 0 to 100 % | 0 % | Vocal fry, the low creak at the bottom of a voice. |

**BREATH / EXTERNAL / OUT**

| Control | Range | Default | What it does |
|---|---|---|---|
| **EFFORT** | 25 to 200 % | 100 % | Lung pressure. More effort is louder. |
| **SOURCE** | 0 to 100 % | 100 % | The mix between the vocal folds (0 %) and the sound at EXT IN (100 %). It has an effect only with a cable in EXT IN. |

### Inputs and output

| Jack | Signal | What it does |
|---|---|---|
| **V/OCT** | 1 V/octave, polyphonic | Pitch. It adds to the PITCH knob. One channel for each voice. |
| **GATE** | 0.1 to 10 V, polyphonic | Starts and stops the breath. 10 V is full breath. A lower voltage is less breath, so an envelope here shapes the loudness. **With no cable, the voice sings all the time.** |
| **RESET** | Trigger | Lyrics start again at the first syllable. |
| **EXT IN** | Audio, approximately ±5 V, polyphonic | An external sound that goes through the vocal tract. See [Talk box](#talk-box). |
| **CV inputs** | 10 V = the full range of the knob, polyphonic | Each CV input adds to its knob. The small knob next to the jack sets the amount from −100 % to +100 %. The default is +100 %. |
| **OUT** | Audio, approximately ±5 V, polyphonic | The voice. One channel for each voice. Loud peaks are soft-clipped and stay in ±10 V. |

A mono cable in a CV input or in EXT IN goes to all voices. A polyphonic cable gives each voice its own
value. The panel shows the values of voice 1.

### Right-click menu

| Item | What it does |
|---|---|
| **Polyphony (max voices)** | 1 to 4. See [Polyphony](#polyphony). |
| **Quality** | **Eco** (the default) or **Full (more CPU)**. See [Quality and CPU](#quality-and-cpu). |
| **Lyrics mode / Beatbox mode** | What the text field does. See [Sing words](#sing-words) and [Beatbox](#beatbox). |
| **Lyric timing** | **Classic** (the default), **Connected** for live gates, or **Score** for written cues. |
| **Balance sung vowels** | Smoothly lift quiet sung vowels by up to 4 dB. Off by default. |
| **English diction** | Shape the L after S and the K and G in words like “coat” and “goat.” Adjust final B and D and the effort on weak syllables. Off by default. |
| **Pronunciation** | See the syllable count, spelling, IPA and words to check. |
| **Text field** | The words, or the beat pattern. |
| **Clear text** | Removes the text. Phona then sings plain vowels again. |

Rack saves these settings and the text in the patch. Initialize (Ctrl+I or Cmd+I) clears the text and
sets one voice, Eco quality, lyrics mode and Classic timing.

## Sing words

1. Right-click Phona.
2. Type words in the text field, for example `how I won-der what you are`.
3. Send gates to GATE and notes to V/OCT.

**Each gate sings the next syllable.**

| Moment | What Phona sings |
|---|---|
| The gate opens | The consonants at the start of the syllable, then the vowel. |
| The gate stays high | The vowel. Change the pitch now and the same vowel moves to the new note. |
| The gate closes | The end of the syllable: the second part of a diphthong and the last consonants. |
| After the last syllable | The text starts again at the first syllable. |

A very short trigger also sings a full, short syllable. RESET goes back to the first syllable.

**Singing a fast line**

Right-click Phona and choose **Lyric timing → Connected**. The change starts on the next
syllable. Phona lets the last breath finish when you leave a rest. When a new gate arrives,
it cuts the breath short and can start forming the next word as the previous one ends.
For very close gates it also shortens consonants to give the sung vowel more time.

The timing follows the spacing of recent gates. After an abrupt speed change it takes a
note to adjust. If several consonants still blur together, leave more space between those
notes. **Classic** keeps the original timing and is selected for older patches. This setting
has no effect on plain vowels or Beatbox.

**Singing from Songz**

For a written melody, **Lyric timing → Score** lets the consonants start before the beat.
It needs a [prepared Songz cue lane](rack-plugin/tools/phona-score/README.md) and one
Fundamental Merge. Patch that lane into Merge 1 and Songz RUN into Merge 2, then patch
Merge to Phona GATE. The note lane still controls V/OCT. Paste the matching lyrics in
Phona. Each cue selects its own syllable so you can start in the middle of a line.
Use Classic or Connected for a normal keyboard gate.

**Check the words before playing**

Open **Pronunciation** below the lyrics. The gate numbers show where each syllable
lands. With Phona Script the numbers start over in each phrase. A question about
spelling means the word may need a pronunciation override. A word with no vowel
takes no gate. Replace a word with IPA in brackets to choose a different reading.
For example, `read [ɹɛd]` sings the present and past forms in that order.
`close [kloʊs]` uses the verb first, then the adjective.

**Balance sung vowels** follows the vowel, pitch and body. While it is on, the
dimmed VOWEL knob no longer sets the overall level of the lyric. **English diction**
leaves more vowel time before a single final B or D and softens the release.
It also lowers the pressure on unstressed syllables. The tongue moves farther
back for the L in “sleep” and “slip.” The singer starts voicing the G in
“goat” earlier and gives the K in “coat” a longer puff of air.

In “gold” and “glow” the singer holds a steady O, like `[gold]` and `[glo]`.
This leaves room for LD in “gold” and gives “glow” a cleaner ending.
“Gold” uses the ordinary G to avoid a nasal attack. “Glass,” “green” and
“gate” keep their usual sounds.

The Pronunciation list shows the dictionary sounds. To keep the earlier L
or G for just one word with diction on, try `[slip]` for “sleep” or `[goʊt]`
for “goat.” The new consonant changes leave explicit IPA alone.

Both switches work with all three timing choices and take
effect as new plans become available between notes. Turn both off for the
earlier sound. In the optional score helper, use `--diction` to match the
diction switch and leave room for final consonants. Add `--stress` to shorten
weak syllables. Omit both flags to reproduce the original cue timing.

**How to write the text**

| Rule | Example |
|---|---|
| The dictionary splits a word into syllables. | `twinkle` is 2 syllables. |
| A hyphen splits a word where you want. Each part is then read as its own word. | `won-der`, `hel-lo`, `sing-ing` |
| Phona reads a word that is not in the dictionary by spelling rules. If it sounds wrong, write it as it sounds, or write its phonemes. | `[taɪ.gɚ]` |
| Capital letters make no difference. | `Star` = `star` |
| The punctuation `. , ; : ! ?` ends a phrase. It is not sung. | `star, how I` |
| Numbers and other symbols are ignored. Write numbers as words. | `two`, not `2` |

These singing syllables are built in: `doh` `re` `ray` `mi` `mee` `fa` `fah` `sol` `soh` `la` `lah`
`ti` `tee` `da` `dah` `ba` `bah` `na` `nah` `ah` `oh` `oo` `ooh` `ee` `doo` `dum` `sha`.

**Good to know**

- The vowel starts after the first consonants. A syllable such as "str" has long consonants, so its
  vowel comes later than the gate. For tight rhythm, use syllables that start with a vowel or with
  one short consonant, or send those gates a little early.
- VOWEL has no effect in lyrics mode. All other controls work, so you can make the singer breathy,
  nasal or rough while it sings words.
- With an empty text field, Phona is the plain vowel voice again.
- The language of the words is English (the CMU Pronouncing Dictionary). For exact sounds or for
  other languages, see [Sing phonemes (IPA)](#sing-phonemes-ipa).

For more than one line of text, and to change lines with a trigger or a CV, use
[Phona Script](#phona-script).

## Sing phonemes (IPA)

From version 2.7.0, you can write the sounds yourself in the
[International Phonetic Alphabet](https://en.wikipedia.org/wiki/International_Phonetic_Alphabet) (IPA).
Put the IPA text in square brackets or between two slashes. Words and IPA can be in the same text:

```
twinkle [twɪŋ.kəl] little /stɑɹ/
```

Use IPA in these conditions:

- The dictionary or the spelling rules give the wrong sound.
- You want the syllables of a word in other places.
- You want a sound or a word of a language other than English.
- You want syllables that are not words.

With English diction off, matching IPA and dictionary sounds use the same gestures. With diction on, the dictionary also supplies word stress.

You can copy IPA text from a dictionary or from an IPA keyboard on the web and paste it into the text
field.

**How to write the text**

| Rule | Example |
|---|---|
| Text in `[ ]` or in `/ /` is IPA. The two give the same result. | `[ʃɑ]` = `/ʃɑ/` |
| A space, a dot or a hyphen starts a new syllable. | `[taɪ.gɚ]` is 2 syllables. |
| With no dot, Phona splits the syllables. One consonant between two vowels starts the next syllable. | `[lɪtəl]` = `[lɪ.təl]` |
| Two vowels with nothing between them are one syllable. The note holds the first vowel. When the gate closes, the voice moves to the second vowel. | `[gəʊ]` is 1 syllable. |
| For two syllables, put a dot between the vowels. | `[vɪ.di.əʊ]` is 3 syllables. |
| A consonant with the syllabic mark is sung as `ə` and the consonant. | `[bʌtn̩]` = `[bʌ.tən]` |
| A part with no vowel is sung with the next syllable. | `[ʃ ɑ]` = `[ʃɑ]` |
| A bracket that is not closed stops at the end of the line or of the phrase. | |
| A slash is IPA only at the start and at the end of a word. | `and/or` is 2 words. |

Each gate sings the next syllable, as with words. The VOWEL plate, Phona View and Phona Scope show an
IPA syllable in brackets.

**Common English sounds**

| IPA | As in | IPA | As in | IPA | As in |
|---|---|---|---|---|---|
| `ɑ` | f**a**ther | `ə` | **a**bout | `ʃ` | **sh**e |
| `æ` | c**a**t | `ɝ` | b**ir**d | `ʒ` | vi**si**on |
| `ʌ` | c**u**p | `ɚ` | butt**er** | `tʃ` | **ch**in |
| `ɛ` | b**e**d | `aɪ` | m**y** | `dʒ` | **j**am |
| `ɪ` | s**i**t | `aʊ` | n**ow** | `θ` | **th**in |
| `i` | s**ee** | `eɪ` | d**ay** | `ð` | **th**is |
| `ɔ` | l**aw** | `oʊ` | g**o** | `ŋ` | si**ng** |
| `ʊ` | b**oo**k | `ɔɪ` | b**oy** | `ɹ` | **r**ed |
| `u` | t**oo** | | | `j` | **y**es |

The letters `b d f g h k l m n p s t v w z` have their usual English sounds.

**All the sounds**

| Type | Symbols |
|---|---|
| Vowels | `a e i o u y æ ø œ ɐ ɑ ɒ ɔ ə ɚ ɛ ɝ ɤ ɨ ɪ ɯ ɿ ʅ ʊ ʌ` |
| Vowels sung as the nearest vowel | `ɜ ɘ ɵ` as `ə`, `ɞ ɶ` as `œ`, `ʉ` as `u`, `ʏ` as `y` |
| Consonants | `b c d f g h j k l m n p q r s t v w x z ç ð ħ ŋ ɕ ɖ ɟ ɢ ɣ ɥ ɦ ɫ ɬ ɭ ɮ ɰ ɱ ɲ ɳ ɴ ɸ ɹ ɻ ɽ ɾ ʀ ʁ ʂ ʃ ʈ ʋ ʎ ʐ ʑ ʒ ʔ ʕ ʙ ʝ β θ χ` |
| Affricates | `ts dz tʃ dʒ pf tɕ dʑ tʂ dʐ` |

**Good to know**

- `r` is a rolled r. The English r is `ɹ`.
- Phona does not sing a symbol that is not in the table. Capital letters are not IPA symbols.
- Marks for stress (`ˈ ˌ`) and length (`ː`) do not change the sound. The gate sets the length of a
  note. But a stress mark or a length mark between two vowels makes two syllables: `[kriˈeɪt]`,
  `[siːɪŋ]`.
- Phona reads tie bars (`t͡ʃ`) and ignores other marks, for example the marks for aspiration and for
  nasal vowels. Use the NASAL control for a nasal sound.
- The voice was adjusted for the sounds of American English. The other sounds come from the same
  voice model, with less adjustment.

## Polyphony

<img src="rack-plugin/docs/images/phona-poly.png" alt="Phona with four voices, a Phona Scope and one Phona View for each voice">

1. Right-click Phona > **Polyphony (max voices)** and choose 1 to 4.
2. Connect a polyphonic cable to V/OCT or to GATE.

- The number of channels in the V/OCT or GATE cable sets how many voices sound, up to the maximum.
- OUT is polyphonic, with one channel for each voice. Many modules read only channel 1 of a
  polyphonic cable. To hear all voices, send OUT to a polyphonic mixer or to a module that adds
  the channels (for example **Sum** from VCV Fundamental).
- All CV inputs and EXT IN are polyphonic, so each voice can have its own vowel, effort or tone.
- In lyrics mode the voices share one text. Notes that start together (in 20 ms or less) sing the
  same syllable, so a chord sings one syllable.
- Each voice uses CPU while it sounds. A voice that is silent for one second stops its
  calculation until the next gate.
- Use one Phona View for each voice to see a choir, as in the picture.

## Talk box

Send an external sound through the vocal tract in place of the vocal folds.

1. Connect an oscillator to **EXT IN**. A sound with many harmonics, such as a saw wave, gives the
   clearest vowels.
2. Set **SOURCE**. 100 % is only the external sound. 0 % is only the vocal folds. Values between
   them mix the two.
3. Move **VOWEL**, **NASAL** and **LARYNX**, by hand or with CV.

- The pitch comes from the external sound, not from V/OCT.
- GATE continues to open and close the sound.
- The vocal tract controls and BREATHY act on the external sound. The controls for the vocal folds
  are greyed.
- A polyphonic cable in EXT IN gives each voice its own source.

> [!NOTE]
> SOURCE starts at 100 %. If you connect a cable to EXT IN and Phona becomes silent, the cable has no
> signal. Send a sound, or turn SOURCE down to hear the vocal folds.

## Beatbox

Beatbox mode is experimental and not finished. It makes drum sounds with the mouth model.

1. Right-click Phona > **Beatbox mode**.
2. Type a pattern in the text field, for example `B t Pf t B . Pf t`.
3. Send a clock to GATE. Each gate plays the next symbol.

| Symbol | Sound |
|---|---|
| `B` | Kick |
| `Pf` | Snare |
| `t` | Closed hat |
| `.` | Rest |

- Put a space between symbols. Capital and small letters are different: `B` is a kick, `b` is not.
- A symbol that Phona does not know is a silent step. The panel shows `?`.
- GATE must have a cable. The height of the gate does not change the loudness.
- RESET starts the pattern again at the next gate.
- Beatbox mode is mono. Only BODY, GATE, RESET and OUT have an effect.
- Phona View and Phona Scope do not show beatbox mode yet.

## Quality and CPU

Right-click Phona > **Quality**.

| Setting | CPU | Sound |
|---|---|---|
| **Eco** (default) | Lower. | The standard sound. |
| **Full (more CPU)** | Approximately 2 to 3 times Eco at 44.1 and 48 kHz. | Slightly darker. |

- At a sample rate of 88.2 kHz and above, Eco and Full are the same.
- Measured on an Apple M4 Max at 48 kHz, outside Rack: one voice uses approximately 4 % of one CPU
  core in Eco and 9 % in Full. The CPU meter in Rack can show different numbers.
- Beatbox mode follows the same setting. In Eco it uses approximately half the CPU.
- Patches made before version 2.4.1 open in Eco.

To use less CPU: use Eco, set **Polyphony (max voices)** no higher than you need, and close the
gate when a voice has nothing to sing.

## Phona View

<img src="rack-plugin/docs/images/phona-view.png" width="300" alt="Phona View">

Phona View shows a side view of the head while the voice sings. Put it next to Phona.

| You see | It is |
|---|---|
| Blue outlines | The head and the body. |
| Green | The tongue. |
| Red | The jaw. |
| Pink | The lips. |
| White | The soft palate, which opens and closes the passage to the nose. |
| Amber light in the throat and mouth | Sound pressure. |
| Moving streaks | Airflow. |
| White sparks | Noise from turbulent air, as in "s", "f" and "sh". |
| A glow in the nose | Air that goes through the nose. |
| The circle marked FOLDS | The vocal folds, seen from above: how far apart they are and how much they vibrate. |

The top line shows the voice number (V1 to V4) and the syllable that sings now.

**VOICE selector** (bottom): **F** follows the newest note. **1 to 4** show that voice. An amber frame
marks the voice on display. Voices that do not exist are dim.

## Phona Scope

<img src="rack-plugin/docs/images/phona-scope.png" width="420" alt="Phona Scope">

Phona Scope is an instrument display for one voice. Put it next to Phona.

| Area | What it shows |
|---|---|
| **Readouts** (top) | PITCH and NOTE, LUNG pressure, LEVEL, VOICING, OPEN Q (the part of each cycle in which the folds are open), NASAL PORT and NARROWEST (the area of the narrowest place in the tract). |
| **SPECTRUM** | The spectrum of the output (amber). The frequency response of the vocal tract (blue) with the formants F1 to F4. |
| **TRACT** | The tract as a tube from the glottis to the lips, with its length. Sound pressure lights it. The nose is a side branch. |
| **FOLDS** | The opening between the folds (white) and the airflow (amber) during the last two cycles. |
| **VOWELS** | F1 against F2, with a trail that fades. The letters are average vowels of American English speakers (Hillenbrand et al. 1995) for the current body. |

The VOICE selector works as in Phona View.

> [!NOTE]
> The formants come from a simple tube model of the tract shape. They are not measured from the
> engine's own filter.

## Phona Script

<img src="rack-plugin/docs/images/phona-script.png" width="280" alt="Phona Script with four phrases">

Phona Script holds 8 lyric phrases. Put it next to Phona, or in the chain of Phona expanders. While it
is attached, its phrases replace the text in Phona's own text field.

**Enter the phrases:** right-click Phona Script > **Phrase 1** to **Phrase 8**. Each phrase can have up
to 255 characters. Empty phrases are skipped.

**How it sings**

- Phona sings the current phrase, one syllable for each gate, and **repeats it** until you choose
  another phrase.
- A new phrase starts at the **next gate**. The syllable that sings now finishes first.
- The phrase that sings is lit. The phrase that comes at the next gate has an amber frame.

**How to choose a phrase**

| Control | What it does |
|---|---|
| **NEXT** (trigger) | The next phrase that has text. After the last phrase, the first one. |
| **RESET** (trigger) | Phrase 1, from its first syllable. |
| **SELECT** (CV) | 0 to 10 V chooses phrase 1 to 8, with 1.25 V for each phrase. A voltage for an empty phrase has no effect. |
| **Click** a phrase on the panel | Chooses that phrase. |

- Phona's own RESET starts the current phrase again from its first syllable.
- In beatbox mode, each phrase is a beat pattern (`B t Pf .`).

## Control from RackMCP

[RackMCP](https://github.com/ColonelKernel/vcv-rack-mcp) lets an AI agent build and change a Rack patch.
An agent can change Rack parameters, but it cannot open a right-click menu. Thus, from version 2.6.1,
each menu item of Phona and Phona Script also has a hidden Rack parameter. These parameters have no
knob on the panel and Rack does not save them. The module saves the settings in the patch, as before.

**Phona**

| ID | Parameter | Values |
|---:|---|---|
| 29 | `Menu: Polyphony (max voices)` | 1 to 4 |
| 30 | `Menu: Quality` | 0 = Eco, 1 = Full (more CPU) |
| 31 | `Menu: Text mode` | 0 = Lyrics, 1 = Beatbox |
| 32 | `Menu: Text (lyrics, or a beatbox pattern)` | Text. See below. |
| 33 | `Action: Clear text` | 1 = remove the text |
| 34 | `Menu: Lyric timing` | 0 = Classic, 1 = Connected, 2 = Score (prepared cue and RUN) |
| 35 | `Menu: Balance sung vowels` | 0 = Off, 1 = On |
| 36 | `Menu: English diction` | 0 = Off, 1 = On |

**Phona Script**

| ID | Parameter | Values |
|---:|---|---|
| 0 to 7 | `Menu: Phrase 1` to `Menu: Phrase 8` | Text. See below. |
| 8 | `Action: Clear all phrases` | 1 = remove all phrases |

**How to use them**

- A **setting** is a number. Write the number, for example 3 to parameter 29 for three voices.
- A **text** is the display value of its parameter. In a RackMCP `set_parameter` operation, use
  `display` with the words, not `value`. `inspect_module` shows the current text as `displayValue`.
  The number of a text parameter has no meaning for you. Do not write it.
- RackMCP accepts a display value of up to 256 characters. For a longer song, use the 8 phrases of
  Phona Script.
- A text can contain IPA in brackets, for example `one [ʃɑ] two`. See
  [Sing phonemes (IPA)](#sing-phonemes-ipa).
- A **command** runs one time when you write 1. It goes back to 0 (Idle) after the next update of the
  Rack window.
- RackMCP Undo puts back the settings and texts of the last transaction. It cannot put back text that a
  command removed.
- Rack Randomize does not change these parameters.

## Patch ideas

- **A singer for your sequencer.** Sequencer CV to V/OCT, sequencer gate to GATE, words in the text
  field. Send the sequencer's reset to RESET so the words and the melody start together.
- **Verse and chorus.** Put the lines in Phona Script. Send a slow clock (for example one pulse for
  each bar) to NEXT.
- **A choir.** Set 4 voices. Play chords from a MIDI-CV module with 4 channels. Add one Phona View for
  each voice. Add reverb.
- **Breath that you can hear.** Send an envelope to GATE in place of a gate. A slow attack gives a
  soft start. Add some BREATHY.
- **A voice that changes.** Send slow random CV to ROUGH, TENSION and LARYNX with small amounts. Add
  a little vibrato. The singer becomes less mechanical.
- **Vowel sequencer.** With an empty text field, send stepped CV to VOWEL and NASAL. The voice
  moves from vowel to vowel in time with your clock.
- **Robot speech.** Send a saw wave or a chord to EXT IN and try words in the text field.
- **Creature sounds.** Push FRY and ROUGH up, move LARYNX with an LFO, and play low notes.

## Troubleshooting

| Problem | Cause and solution |
|---|---|
| No sound. | Look at the light on Phona. If it is green, look at the cable from OUT. If GATE has a cable, the voice sings only while the gate is high. In beatbox mode, GATE must have a cable. |
| No sound after I connect EXT IN. | SOURCE is at 100 % and the cable has no signal. Send a sound to EXT IN or turn SOURCE down. |
| The VOWEL knob does nothing. | The text field has text, so the words control the vowel. Use **Clear text**. |
| The voice does not stop. | GATE has no cable. Connect a gate. |
| I hear only one voice of a chord. | The module after OUT reads only channel 1. Use a polyphonic mixer or **Sum**. Make sure that **Polyphony (max voices)** is more than 1. |
| The notes are one octave too low. | PITCH starts at C3. Set it to C4. |
| A syllable comes late. | The vowel starts after the first consonants. See [Sing words](#sing-words). |
| A word sounds wrong. | Write it as it sounds, or split it with hyphens. |
| A View, Scope or Script shows "PLACE NEXT TO PHONA", or its link light is off. | The module must touch Phona or a Phona expander. Remove gaps and modules of other plugins from the chain. |
| The light is red. | A voice stopped because of an error. Wait one second. If the light stays red, please [report it](https://github.com/millxing/Phona/issues) with your settings. |
| Rack shows each module two times. | Old `Phona` files from 2.4.1 or older are in the plugins folder. Remove them. |
| An old patch shows missing modules. | The plugin name changed in 2.5.0. Add the modules again. |
| The CPU use is too high. | Use Eco quality and fewer voices. See [Quality and CPU](#quality-and-cpu). |

To report a problem, open an [issue](https://github.com/millxing/Phona/issues). Include your system,
the Rack version, the sample rate and the Phona version.

## Known limits

- The dictionary is English only. For other languages, write the sounds in IPA.
- In lyrics mode, the vowel comes after the first consonants. Phona cannot know the next gate before
  it arrives, so it cannot start consonants early.
- Some consonants are hard to tell apart, for example "pie" and "bye".
- Beatbox mode is experimental and mono.
- Phona View and Phona Scope do not show beatbox mode.
- You enter the text in the right-click menu. There is no text editor on the panel.

## How Phona was made

**This plugin was vibe coded.** AI coding agents wrote the code. A human engineer gave the
instructions.

- **The human engineer** does not know Rust and has not written C++ in many years.
- **Models:** Claude Fable 5.2, Claude Opus 5.5, GPT-6.2 Astra and GPT-6.2 Sol.
- **Verification:** agents did independent verifications of the code of other agents. This was done
  again and again during development.
- **Panel design:** a panel of agents gave feedback on the UI and UX elements of the module panels.
  The design changed after each round of feedback.

This disclosure is about the Phona plugin code in this repository. The Chimera engine is a separate
project by Jameson Hodge.

## Build from source

The plugin is C++ for Rack and Rust for the engine. You need the Rack SDK 2.6.6, a Rust toolchain and `zstd`.

```sh
git clone https://github.com/millxing/Phona && cd Phona
git clone https://github.com/jamesondh/chimera-vocal-synth engine && git -C engine checkout 9ce7771
git -C engine apply ../rack-plugin/engine-fork.patch
# download Rack SDK 2.6.6 for your platform into sdk/Rack-SDK
cd rack-plugin
make install   # or: make share  (package without the build machine's user name, in share/)
```

Tests: `cd rack-plugin/rust && cargo test --release -- --test-threads=1`, and the scripts in
`rack-plugin/tests/` (`poly.sh`, `view.sh`, `menu.sh`).

More detail on the design and the measurements: [rack-plugin/HANDOFF.md](rack-plugin/HANDOFF.md).

## Credits and license

- The voice is the [Chimera vocal synthesis engine](https://github.com/jamesondh/chimera-vocal-synth)
  by Jameson Hodge (MIT). You can try the engine in a browser at
  [chimera-vocal-synth.vercel.app](https://chimera-vocal-synth.vercel.app/).
- Pronunciations come from the CMU Pronouncing Dictionary. It has its own license:
  [rack-plugin/LICENSE-CMUDICT.txt](rack-plugin/LICENSE-CMUDICT.txt).
- The reference vowels in Phona Scope are from Hillenbrand et al. (1995).
- Phona is by [Spunoza](https://github.com/millxing) ([entangledparticles.xyz](https://entangledparticles.xyz/)).

Phona is MIT licensed. See [rack-plugin/LICENSE](rack-plugin/LICENSE). It includes the MIT notice of
the Chimera engine.
