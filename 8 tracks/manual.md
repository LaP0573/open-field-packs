# 8 tracks

A new type of tape, STUDIO 8-TRACK: eight tracks instead of four. Tracks 5 to 8 record, play, loop, lift, drop, clear and undo like 1 to 4, and the tape, mixer and signal-flow screens show all eight.

## Make an 8-track tape

`shift` + `tape`, turn `blue`, press `T3`

In the tape list, turn `blue` one step past STUDIO 4-TRACK, to **STUDIO 8-TRACK**, and press `T3` (**NEW**). It takes one of the unit's eight places, like any tape.

Tapes of the other types have four tracks, and work as on a unit without the pack. A tape's type is chosen when you make it: a 4-track tape can't become an 8-track one.

> Tapes from an older 8 tracks: one with something on tracks 5 to 8 keeps its eight tracks, whatever its type. One with nothing there has four from now on.

## Tracks 5 to 8

hold `tape`, press `T1` / `T2` / `T3` / `T4`

On an 8-track tape, hold `tape` and press `T1` to `T4` to select track 5 to 8. `T1` to `T4` on their own still pick 1 to 4. The selected track's number shows at the top left.

![The tape with track 6 selected: 6 at the top left, the tracks' lanes along the bottom](manual/tape.png)

## The keys on the tape

| Hold `tape` and | What it does |
| --- | --- |
| hold `T1` to `T4` | Solo track 5 to 8, the same way holding `T1` to `T4` solos 1 to 4. Hold several to solo them together. |
| `shift` + `T1` to `T4` | Mute or unmute track 5 to 8. `shift` + `T1` to `T4` without `tape` still mutes 1 to 4. |
| turn `blue` / `ochre` | Volume and pan of the selected track, any of the eight. With tape automation on, `blue` jumps between its marks instead: set the volume in the mixer. |

## In the mixer

hold `mixer`

On the levels page, hold the `mixer` key to see tracks 5 to 8. While you hold it:

- the knobs set their levels;
- `shift` + a knob sets their pan, and `shift` + a click puts it back in the centre;
- a click of a knob, or `shift` + `T1` to `T4`, mutes or unmutes that track.

Let go and you're back on 1 to 4.

## Tracks 5 to 8 over USB

`shift` + `COM`, then `T1`

Go down **SYSTEM** to **USB TRACKS**, under the unit's own **USB MODE**. It picks what the computer gets on the track channels:

| USB TRACKS | On the computer |
| --- | --- |
| 1-4 | Tracks 1 to 4 in stereo, as the unit does by itself. |
| 5-8 | Tracks 5 to 8 in stereo, in place of 1 to 4. |
| 8 MONO | All eight at once, one channel each, track 1 first and track 8 last. |

**USB MODE** has to be on 8 CH or 10 CH. On 2 CH the computer only gets the stereo mix.

- With a 4-track tape loaded, the computer gets tracks 1 to 4, whatever you picked.
- For all eight in stereo, record two passes: one on 1-4, one on 5-8.
- On 8 MONO a track's left and right are mixed into one channel, so its pan is gone.
- The channel names on the computer still say Track 1 to Track 4, whatever you pick.
- What you play live goes out on the selected track's channels. On 5-8, select one of tracks 5 to 8 to hear it there.

## Good to know

- Everything stays with the tape: the audio, the clips, the volume and pan of 5 to 8, and which track was selected. Mutes aren't saved, same as stock.
- On a full disk your tapes stay whole. If a red notice says **DISK FULL: TAPE NOT SAVED** (open-field 0.55 or newer), free some room on the unit, by deleting a sound for example, with that tape still loaded: it's saved by itself within about ten seconds. Until then, don't load another tape, don't open the disk mode and don't switch off, or what you recorded after the disk filled up is lost.
- With scratch tape, undo and redo work on all eight tracks after you switch to the scratch and back. This needs open-field 0.55 or newer.
- Tape automation's levels above 100 are heard with 8 tracks 25 or newer, on all eight tracks.
- In disk mode, the folder of an 8-track tape shows **track_5.wav** to **track_8.wav** next to the usual four.
- Don't copy a file onto **track_5.wav** to **track_8.wav** in disk mode: importing onto tracks 5 to 8 is not supported.
- Import onto **track_1.wav** to **track_4.wav** only in the folder of the tape that is loaded on the unit. An import into another tape can give that tape the loaded tape's settings and lose the clips of its tracks 5 to 8.
- Not tried on a unit yet: a playing tape recorded over USB with USB TRACKS, MIDI control of tracks 5 to 8, and the cassette and mini-disc tape styles with eight tracks.
- Without the pack, an 8-track tape shows as a STUDIO 4-TRACK tape and still plays: tracks 1 to 4 are stored exactly the way it stores them, and 5 to 8 sit beside them in files it leaves alone.

> One thing to watch: if you record on that tape without the pack, the firmware may reuse tape that tracks 5 to 8 were using. When the pack is back, those parts of 5 to 8 play silence. Tracks 1 to 4 are never touched.

## Version 33

New: room for the longer tapes of the packs `disk mini max` (twelve minutes) and `mixtape` (twenty-four minutes). Nothing changes without them.

Fixed in 32: a copy of a tape keeps the levels and pans of tracks 5 to 8.

## Version 30

New: eight tracks are a type of tape, **STUDIO 8-TRACK**, right after STUDIO 4-TRACK in the tape list. Before, every tape had eight.

To go back, copy 8 tracks 29 over it: [its file is at commit `554e722`](https://github.com/LaP0573/open-field-packs/raw/554e72229df76134a20c4dc24cd4582888c0809d/8%20tracks.pack).

## Version 29

New: **USB TRACKS**, tracks 5 to 8 over USB, or all eight in mono. It starts on 1-4, as before.

Fixed: recording over USB, your tracks stay on their own channels. Before, from the second recording on, they could all arrive a few channels further along, nearly every time in 10 CH.

To go back, copy 8 tracks 27 over it: [its file is at commit `1f6f08b`](https://github.com/LaP0573/open-field-packs/raw/1f6f08b23b2506e8e43db8ce28777eb8bce5c911/8%20tracks.pack).

## Version 19

Copy a tape's folder off the unit in disk mode and **track_5.wav** to **track_8.wav** now hold their audio. Before 19 they came out empty. Copying files back onto **track_5.wav** to **track_8.wav** isn't supported, so leave those four alone when you copy onto the unit.

To go back, copy 8 tracks 18 over it: [its file is at commit `eb76f11`](https://github.com/LaP0573/open-field-packs/raw/eb76f11e3192d9f0e1957b1ebb5fc2216b805ed7/8%20tracks.pack).
