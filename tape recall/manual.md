# Sounds and settings per tape

Each tape keeps its own sounds and its own master settings. There is nothing to press: a change is kept as you make it.

## What a tape keeps

While PER TAPE is on, and it is on from the start, each tape has synth and drum sounds of its own: their settings, effect and LFO, what other packs keep with a sound, and the recordings of samplers and drum kits. SAVE SLOTS says which of the sixteen.

Always, whatever the settings:

- the master EQ, the master effect with its on/off switch (and another pack's effect on it), and the compressor
- the mixer's two memories, M1 and M2
- the tape speed

You don't save anything by hand.

## The settings

In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to TAPE RECALL and press it. The ochre knob picks a setting, the red knob changes it, T1 goes back.

| Setting | Choices | From the start |
| --- | --- | --- |
| **PER TAPE** | off, on: each tape has its own sounds. Off, the sounds stay as they are when you change tapes, as on a stock unit | on |
| **SAVE SLOTS** | 1 BY 1: the sounds you play or change on the tape. ALL: all sixteen | ALL |
| **LOAD SLOTS** | 1 BY 1: a sound comes back when you go to it. ALL: all of them, one after the other, when the tape is loaded | ALL |
| **ACTIVE SOUND** | STAY: the sound you're playing goes on until you go to a slot. SWITCH: it changes at once | SWITCH |
| **IMPORT/EXPORT** | off, on: a tape's folder in MTP mode also holds its sounds | off |

You go to a sound with synth, drum or the sequencer, or by picking another of the eight.

As they come, the settings do what version 9 did. To play on through a tape change, set ACTIVE SOUND to STAY. For the least work, set SAVE SLOTS and LOAD SLOTS to 1 BY 1.

## Changing tapes

With LOAD SLOTS on ALL, sixteen sounds take about six seconds. A sound you go to meanwhile comes first.

While sounds are loaded or saved on their own, with LOAD SLOTS or SAVE SLOTS on ALL, a small note sits in the top-right corner: the word "sounds" over sixteen marks, the eight synth sounds then the eight drum sounds. A mark lights up when its sound is done, the newest one red, and the note goes away at the end. A new tape shows it too, while it gets its own copy of the sounds.

To save time, the recordings of samplers and kits are moved into and out of a tape's folder, not copied. They go to the folder of the tape you leave first of all, so a sound you pick right after the change can't replace one. A copy is made only when a sound plays on, as with a new tape.

A tape can keep any of the sixteen slots, few or all. A slot the tape keeps nothing for plays on what is there. So with SAVE SLOTS on 1 BY 1, a sound you neither played nor changed can be another one when you come back. One note is enough to keep it, from the keyboard, a sequencer or MIDI; opening a slot to look at it is not.

## Import and export

With IMPORT/EXPORT on, a tape's folder holds `synth_1.json` to `synth_8.json` and `drum_1.json` to `drum_8.json`, one for each sound the tape keeps, and a `.raw` of the same name with the recording of a sampler or a kit. The master settings are in `tape.json`, as always.

The MTP mode is under shift + COM. The unit's DISK mode is another one: it holds presets only, not tapes.

- **To save a tape**, copy its whole folder to the computer.
- **To bring it back**, copy the folder into `tapes`, then load the tape. Its sounds come with it, and it never mixes with a tape that is still on the unit.
- **To replace one sound**, copy its `.json`, and its `.raw` if it has one, into a tape's folder.
- A sound's file that is damaged, cut short or without its recording is thrown away, and the tape keeps the sound it has. A `.raw` cut short can't be told from a short recording: let the copy end. Deleting a sound's file on the computer does not delete it from the tape.

## Good to know

- You can change the settings at any time. Turn SAVE SLOTS to ALL, or PER TAPE on while it is on ALL, and the tape takes the sounds playing now: in the slots it keeps nothing for with the first, in all sixteen with the second.
- A copy of a tape takes its sounds and settings along.
- With scratch tape, a scratch has no sounds or settings of its own. What you change there is kept with its tape.
- If the power goes in the middle of a change of tapes, the next start goes on with it.
- When you delete a tape, its sounds go at the next start, unless another pack still keeps that tape.
- A sound that can't be loaded stays kept with its tape and is tried again. Until then, only a sound you pick there yourself takes its place.
- Each sound has its own file. Tapes from version 9 are converted when they are loaded, or on their own with IMPORT/EXPORT on. One that can't be read is left as it is and tried again. Version 9 can't read the new files: don't go back to it.
- Tapes saved with save mod keep their master EQ, effect, compressor, M1, M2 and speed. Don't run it beside save mod.
- It needs open-field 0.52 or newer (base 79).
- It changes two places in the firmware, both for IMPORT/EXPORT.

## Where it came from

tape recall began as save mod, made by [Reverdy-Carrasco](https://github.com/Reverdy-Carrasco). They wrote versions 1 to 4 ([save-mod](https://github.com/Reverdy-Carrasco/save-mod)) and handed it over in December 2026. Version 5 is save mod 4 with the sounds per tape joined to it, under a new name. Their code is in `save_mod.cpp`, under the MIT licence, with their notice at the top. Thank you, Reverdy-Carrasco.
