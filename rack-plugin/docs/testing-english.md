# Listen to English lyrics in Phona 2.8.0

This is a community prerelease for VCV Rack 2. It replaces the installed **Spunoza** plugin. Save a copy of any patch you use for testing. To go back, close Rack and reinstall the [stable build](https://github.com/millxing/Phona/releases/latest). Keep your test patches separate because older versions lack the new lyric settings.

## A two-minute test

1. [Install the file for your platform](../../README.md#download-and-install). Use the [2.8.0 prerelease](https://github.com/millxing/Phona/releases/tag/v2.8.0). Add **Spunoza Phona**. Connect a keyboard or sequencer to **V/OCT** and **GATE** and listen to Phona through your usual output at a comfortable level. You can use a fixed pitch and gates alone.
2. Right-click Phona, choose Lyrics mode and enter `glass green gold glow`. Play four notes around middle C. Give each word about a second and leave a short gap. Keep **Lyric timing** on **Classic**. Listen once with **English diction** off, then enable it, reset and repeat the same four notes.
3. Listen for a distinct G in “gold,” the LD at its end, and a smooth final O in “glow.” Do you hear “cold,” “mole” or “close” instead? “Glass” and “green” are controls. They should sound much the same both times.
4. Try `gold lights swim` and `let the street lights glow`. Play one note per word. Try **Connected** with shorter gaps. Keep the same pitches and gate lengths between passes. Can you hear the S in “lights”?
5. Try `see two red sheep sleep`. Turn **Balance sung vowels** on and off. Do the quiet vowels stay audible without jumping out? Try the other voice and, if convenient, the other quality setting.

**Score** expects a [prepared Songz cue and RUN signal](../tools/phona-score/README.md). Choose Classic or Connected for regular gates. The pronunciation menu shows dictionary sounds. To force the original vowel glides with English diction on, type `[goʊld] [gloʊ]`.

## What would help

[Report your results on GitHub](https://github.com/millxing/Phona/issues). Include the words you entered, what you heard, and which setting helped. For a repeatable test, include the notes, tempo or gate spacing, body, quality, sample rate, operating system, Rack version and plugin version. A short dry recording of your own words is welcome. Please remove personal information and unrelated modules from shared patches.
