# 8 tracks

A new type of tape, **STUDIO 8-TRACK**: eight tracks instead of four. Tracks 5 to 8 record, play, loop, lift, drop, clear and undo just like 1 to 4, and the tape, mixer and signal-flow screens show all eight.

## Make an 8-track tape

Press shift + tape to open the tape list, turn the blue knob one step past STUDIO 4-TRACK, to **STUDIO 8-TRACK**, and press NEW. Like any tape it takes one of the unit's eight places; the list loads, copies, names and deletes it as it does the others.

The other types (STUDIO 4-TRACK, VINTAGE, PORTA, DISK MINI) are the unit's own again: four tracks, the unit's keys and the unit's screens. The type is chosen when a tape is made, as on the unit: a 4-track tape can't be turned into an 8-track one.

**Tapes you made with an older 8 tracks:** a tape with something on tracks 5 to 8 keeps its eight tracks, whatever its type. One with nothing there is a 4-track tape from now on.

## Controls

On an 8-track tape:

- **Hold tape + press T1 to T4**: select track 5 to 8. T1 to T4 on their own still pick 1 to 4.
- **Hold tape + hold T1 to T4**: solo track 5 to 8, the same way holding T1 to T4 solos 1 to 4. Hold several to solo them together.
- **Hold tape + shift + T1 to T4**: mute or unmute track 5 to 8. Shift + T1 to T4 still mutes 1 to 4.
- **Hold tape + blue / ochre**: volume and pan of the selected track, any of the eight. With tape automation on, hold tape + blue jumps between its marks instead: set the volume in the mixer.

In the mixer, on the levels page:

- **Hold the mixer key** to see tracks 5 to 8. While you hold it, the knobs set their levels, shift + a knob their pan (shift + a click puts it back in the centre), and a click of a knob or shift + T1 to T4 mutes or unmutes that track. Let go and you're back on 1 to 4.

## Over USB

The unit can send its tape tracks to a computer separately, but only four of them, in stereo. The setting **USB TRACKS** picks which ones. Press shift + COM, then T1, and go down **SYSTEM**: it's the line under the unit's own **USB MODE**.

- **1-4**: tracks 1 to 4 in stereo, as the unit does by itself.
- **5-8**: tracks 5 to 8 in stereo, in place of 1 to 4.
- **8 MONO**: all eight at once, one channel each. Track 1 is on the first track channel, track 2 on the next, and so on to track 8.

While a 4-track tape is loaded, the unit sends tracks 1 to 4, whatever you picked.

USB MODE has to be on 8 CH (the tracks alone) or 10 CH (the stereo mix first, then the tracks). On 2 CH the computer only gets the stereo mix, with all eight tracks in it.

- To record all eight in stereo, take two passes: one on 1-4, one on 5-8.
- On 8 MONO a track's left and right are mixed into one channel, so its pan is gone, and a track panned to one side comes out quieter.
- The channel names on the computer don't change: they say Track 1 to Track 4 whatever you pick.
- What you play live goes out on the selected track's channels. On 5-8 with one of tracks 1 to 4 selected, it goes out on none of the track channels.

The setting is kept when you switch the unit off.

## What's saved

Everything stays with the tape: the audio, the clips, the volume and pan of 5 to 8, and which track was selected. Mutes aren't saved, same as stock.

In disk mode, the folder of an 8-track tape shows `track_5.wav` to `track_8.wav` next to the usual four.

## When the disk is full

A save of the tape that doesn't go through whole never replaces the last good one, so a full disk no longer empties a tape.

With open-field 0.55 or newer, a red notice at the top left says DISK FULL: TAPE NOT SAVED when a recording couldn't be saved. Free some room on the unit, by deleting a sound for example, and leave that tape loaded: it's saved by itself within about ten seconds.

**Until then, don't load another tape, don't open the disk mode and don't switch off.** The tape would go back to its last good save, and what you recorded after the disk filled up would be lost. Don't keep recording over the same spot either.

On an older open-field your tapes are kept the same way, but the screen says nothing.

## Without the pack

The stock firmware shows an 8-track tape as a STUDIO 4-TRACK tape and still plays it: tracks 1 to 4 are stored exactly the way it stores them, and 5 to 8 sit beside them in files it leaves alone.

One thing to watch: if you record on that tape without the pack, the firmware may reuse tape that tracks 5 to 8 were using. When the pack is back, those parts of 5 to 8 play silence. Tracks 1 to 4 are never touched.

## Not tried on a unit yet

A playing tape recorded over USB with the USB TRACKS setting (live notes only so far, see version 29), MIDI control of tracks 5 to 8 (channels 5 to 8 should set their level, pan and mute), and the cassette and mini-disc tape styles with eight tracks. Importing a file onto `track_5.wav` to `track_8.wav` in disk mode is not supported: don't.

## Versions 31 to 33

- **31 and 33** make room for longer tapes, for packs that bring them: four tracks and twelve minutes ([disk mini max](https://github.com/Reverdy-Carrasco/disk-mini-max)), and two tracks and twenty-four minutes ([mixtape](https://github.com/Reverdy-Carrasco/mixtape), which needs `disk mini max` too next to this pack). What is past six minutes is kept where tracks 5 to 8 are on a STUDIO 8-TRACK tape. Without such a pack nothing changes.
- **32** fixes a copy of a tape (shift + NEW): tracks 5 to 8 keep their levels and pans. They went back to 99 and centre.

With 29 or older, don't open or record on one of those longer tapes: it takes the same room for tracks 5 to 8.

Version 33 has run in an emulator of the unit with 16 packs: takes on tracks 1, 6 and 8, lift, drop, undo and a copy came out the same as with 32. It also runs on a unit.

### For other packs: a longer tape

`op1f_tape_long(on)` says which tape is about to be opened; call it before the tape's store is opened. 1: four tracks and twelve minutes. 3: two tracks and twenty-four minutes. 0: any other tape. Call it once with 2, or with 4 for the second kind, before any tape is opened, to say that such a type is there. Your pack gives the firmware the tape's length. Declare it weak, and look for the words `op1f_tape_long_1` (31 or newer) and `op1f_tape_pair_1` (33 or newer).

## Version 30

Eight tracks become a choice: until 29 every tape had them, now a tape has them when you make it a STUDIO 8-TRACK (see the top of this page). On such a tape nothing changes from 29: the same keys, screens and sound. On every other tape the unit is stock.

A tape that a pack makes without asking you for a type, such as a scratch tape, has as many tracks as the tape you were on. Dropping what you lifted from all tracks of an 8-track tape onto a 4-track one drops tracks 1 to 4.

Two things to know. With sidechain, the duck page shows eight meters on a 4-track tape too. And with a pack that draws the tape list itself (op-1 tape 9, vtape), the title says STUDIO 8-TRACK but the picture under it is the 4-track machine. On the blue knob, the list now goes one type at a time, however fast you turn.

Version 30 has run in an emulator of the unit on open-field. On 4-track tapes, the tape, mixer, help and signal-flow screens matched the stock unit's pixel for pixel, also after switching from an 8-track tape; on an 8-track tape they matched version 29's. Making, loading, copying and deleting 8-track tapes, tapes recorded with 29, a restart, disk mode's list of files, and running with op-1 tape, tape recall, scratch tape, sidechain and tape automation were tried too, as were undo and redo on both kinds of tape, with no fault in the log. It has also run on a unit with 98 packs, on open-field 0.58: making an 8-track tape and switching between it and a 4-track one.

To go back, copy 8 tracks 29 over it: [its file is at commit `554e722`](https://github.com/LaP0573/open-field-packs/raw/554e72229df76134a20c4dc24cd4582888c0809d/8%20tracks.pack).

### For other packs: four tracks or eight

`op1f_eight_tracks` is a 32-bit word: 1 while the loaded tape has eight tracks, 0 while it has four. It's set as a tape is loaded, before the base tells your pack of the load. Read it, never write it, and declare it weak: where the name isn't there but `op1f_ext_params` is, 8 tracks is older than 30 and every tape has eight. `op1f_cache_tracks` (8 or 4) and `op1f_ext_api` (1 or 0) follow the tape too, so read them each time, not once at the start. In the tape's json the type is a studio tape's, with a member beside it, `"op1f_8_tracks": 1`.

## Version 29

There's no public version 28: 29 comes right after 27, with two things that both have to do with recording over USB.

It adds the USB TRACKS setting: tracks 5 to 8 over USB in place of 1 to 4, or all eight at once in mono (see Over USB above). It starts on 1-4, which sends the same tracks as 27.

And your tracks stay on their own channels. Before, the first recording after switching the unit on was fine, but on the next ones every track could arrive a few channels further along: nearly every time in 10 CH, now and then in 8 CH. A bit of the last recording stayed behind in the unit's USB chip and got in the way of the next one. From what I've read in the firmware it's the unit's own doing, not the pack's. 29 clears it out each time a recording ends. There's nothing to set.

It has run on a unit with 60 packs, recorded on a Windows PC. In 10 CH, 14 recordings out of 14 came in on the wrong channels when the one before was made without the fix. With it, all 21 were right. In 8 CH it was 1 out of 9 without the fix and none out of 8 with it. The unit's log showed no faults.

I tried USB TRACKS there before the fix went in, with a live note on each of the eight tracks, on all three choices, in 8 CH and in 10 CH. Leaving aside the recordings that came in moved as a whole, each track the setting sends was on its own channels and the others were silent. With the fix in, I've made one such recording, on 1-4 in 10 CH, and it was right too. No tape was played for any of this, and I haven't tried it on a Mac.

To go back, copy 8 tracks 27 over it: [its file is at commit `1f6f08b`](https://github.com/LaP0573/open-field-packs/raw/1f6f08b23b2506e8e43db8ce28777eb8bce5c911/8%20tracks.pack).

## Version 27

Version 27 changes nothing you see or hear on its own. It offers one more name to other packs, `op1f_track_level_set`, so a pack can set the mixer level of tracks 5 to 8, as it already can for tracks 1 to 4. The level is saved with the tape. It's there for a pack like Mixer Levels, which starts a new tape at the level you like: with it, all eight tracks can follow. If none of your packs calls it, 27 does exactly what 26 did.

Version 27 has run in an emulator of the unit on open-field 0.56, with tape automation 15, scratch tape 1, tape recall 9 and a small test pack that sets levels. A new tape, a copy and a scratch tape kept the 70 it gave tracks 5 to 8. Levels it set came back after a restart, the mixer showed them right away, and its knobs carried on from there. Tape automation's levels worked on top of them as before, and the log showed no faults. It hasn't been on a unit yet.

To go back, copy 8 tracks 26 over it: [its file is at commit `40ee247`](https://github.com/LaP0573/open-field-packs/raw/40ee24794a44fae7fa7d11a73648df768442c08e/8%20tracks.pack).

### For other packs: set the level of tracks 5 to 8

`op1f_track_level_set(track, level)`: `track` is 5 to 8, `level` 0 to `0x7FFFFFFF`, the scale of tracks 1 to 4 (the mixer shows `0x7FFFFFFF` as 99, `0x5A820000` as 70). Call it from your pack's frame function, never from the audio thread.

- It answers 1 when it's done: the track plays at that level from the next block of sound on, ramped like a turn of the knob, the mixer shows it, and it's saved with the tape a moment later. Like the knob, a level set just before the unit leaves a tape (up to about two seconds, when it's busy) may not make it into that tape: it then comes back with the level it had before.
- It answers 0 when nothing was changed: there's no such track or level, or it's too early. A new tape starts with tracks 5 to 8 at 99 and a copy, from version 32 on, with its original's levels, and 8 tracks sets that a moment after the tape is loaded, so a level set before then would be lost. The same goes while a tape is being changed and while disk mode is open. Try again at your next frame, and stop trying when the base tells you another tape was loaded: that one has levels of its own.

```cpp
extern "C" int __attribute__((weak)) op1f_track_level_set(int track, unsigned level) asm("op1f_track_level_set");

static bool wanted;

// your keeps ask's `changed`: a new tape or a copy is wanted, a tape loaded has its own levels
static void my_changed(unsigned where, unsigned, unsigned how) {
    if (where != OP1F_KEEP_TAPE) return;
    if (how == OP1F_KEPT_MADE) wanted = true;
    if (how == OP1F_KEPT_LOADED) wanted = false;
}

static void my_frame(const Op1fFrame*) {
    if (!wanted) return;
    if (&op1f_track_level_set == 0) {     // no 8 tracks, or one before 27
        wanted = false;
        return;
    }
    bool done = true;
    for (int track = 5; track <= 8; ++track)
        if (!op1f_track_level_set(track, 0x5A820000)) done = false;
    if (done) wanted = false;             // else again at the next frame
}
```

To read a level, use `op1f_ext_params` (version 21). The mute is left alone: a muted track keeps the level for when you hear it again. If your pack moves a level all the time, use `op1f_track_gain_join` instead: this one is the tape's own level, and every new value saves the tape. The whole contract is the comment at the top of `build_r89_track_level.cpp`.

## Version 26

Version 26 changes nothing you see or hear on its own. It offers one more name to other packs, `op1f_undo_join`, so a pack that makes several lifts and drops in a row can have them undone as one step, on tracks 5 to 8 as on 1 to 4. Copy+Paste uses it: its copies, each a drop of the unit's own with its red bar, then come back with one press of undo. If none of your packs calls it, 26 does exactly what 25 did.

Version 26 has run in an emulator of the unit on open-field 0.56 with Copy+Paste. A paste of 8 copies on track 6, and one on track 3, went away with one press of undo and came back with one press of redo, the audio from before the paste untouched; with 25, one undo took back only the last copy. Your own lifts and drops still undo one at a time, with or without Copy+Paste, and the log showed no fault of either pack. It hasn't been on a unit yet.

To go back, copy 8 tracks 25 over it: [its file is at commit `ad1ea9e`](https://github.com/LaP0573/open-field-packs/raw/ad1ea9ea90cf106bf98269e00eb4cad48343e3d3/8%20tracks.pack).

### For other packs: one undo step for several edits

`op1f_undo_join(on)`: call it with 1 before a run of edits and with 0 after it, from the pack's own thread (not the audio thread). In between, the first edit takes its undo snapshot as ever, and the later ones take none: they only make the room they ask for and mark the map for saving, so their changes join the step the first one began. One undo then takes the whole run back, on all eight tracks. It answers 1. Declare it weak (`extern "C" int __attribute__((weak)) op1f_undo_join(int) asm("op1f_undo_join");`), so that the pack still loads without 8 tracks or with a version before 26, and check that its address is not 0 before calling it. Always call it with 0 again, also when the run fails partway.

8 tracks ends a join by itself, with a line in the log, when the tape is switched or erased, 20 seconds after it began, after 4096 joined edits, and when undo or redo moved the step during the join: the next edit is then a step of its own, as ever. The whole contract is the comment above `op1f_undo_join` in `build_b_storage.cpp`.

## Version 25

Version 25 changes nothing you hear on its own. It lets another pack turn a tape track up past the level it was recorded at, up to four times its signal, on any of the eight tracks. Tape automation 15 uses it for its levels above 100: with an older 8 tracks they play as 100. If none of your packs uses it, 25 plays exactly like 24.

Version 25 has run in an emulator of the unit on open-field 0.55 with tape automation 15. A level of 200 played 6.0 dB louder on track 1 and on track 5, and a fade from 100 to 200 had no click. There were no faults in the log. It hasn't been on a unit yet.

To go back, copy 8 tracks 24 over it: [its file is at commit `c61f66f`](https://github.com/LaP0573/open-field-packs/raw/c61f66feabcc65b0d99321f4435c1aaafbced5c1/8%20tracks.pack).

### For other packs: a track above its recorded level

`op1f_track_gain_join` only turns tracks down. `op1f_track_gain4_join(fn)` takes gains up to four times, so a pack can raise a track above the level it was recorded at.

- Declare it weak and call it the way you call `op1f_track_gain_join`: once, from any thread but the audio thread, with a function of your own. It answers 1 when `fn` is on the list, 0 when `fn` is 0 or the list is full (8 functions). There's no leave. Give your function to one of the two lists, never both: to this one where 8 tracks offers it (the name isn't 0), else to `op1f_track_gain_join`.
- 8 tracks calls `fn(gains)` on the audio thread once every block of 64 samples while the tape moves. `gains[0]` to `gains[7]` are tracks 1 to 8, each `0x20000000` (1.0, the track as recorded) when `fn` is called. Write the gain you want for this block, from 0 (silent) to `0x7FFFFFFF` (just under four times); below 0 counts as 0. The rules of `op1f_track_gain_join` hold in `fn`: nothing that waits, no log, no float, no division.
- 8 tracks multiplies every function's gains together, then with those of `op1f_track_gain_join`, into one gain per track. Above 1.0 it raises the track after its volume, pan, mute and solo: tracks 1 to 4 where the tape is read, tracks 5 to 8 in the mixer, saturating at full scale and ramped from block to block, so a change doesn't click.
- It changes what you hear, and what the album records, never what's on the tape.
- Other packs can read each track's whole gain in `op1f_track_gain4[0..7]`, in the same form.
- With nothing joined, every sample is 24's, bit for bit. `op1f_track_gain_join` works as before.

The whole contract is the comment at the top of `build_r44_track_gains.cpp`.

## Version 24

Version 24 does two things. It keeps your tapes whole on a full disk, as described above: before, 8 tracks put a save cut short in the place of the good one, and the tape could come back empty. And with scratch tape it keeps the undo steps of tracks 5 to 8 while you're on the other side, so undo and redo work on all eight tracks after you switch back. That second part needs open-field 0.55. There was no public version 23.

Version 24 has run on a unit with 48 packs, scratch tape and tape recall among them: recordings on tracks 1 and 5 of a scratch, a lift there dropped on its tape, undo on both sides, 80 switches in a row and a restart, with no fault in the unit's log. The full disk was tried in an emulator only, with many amounts of room left. It hasn't been tried on a unit yet.

To go back, copy 8 tracks 22 over it: [its file is at commit `3297e1e`](https://github.com/LaP0573/open-field-packs/raw/3297e1ea76af73bae916f19b142b5f19d41e2869/8%20tracks.pack).

## Version 22

Version 22 changes nothing you see or hear on its own. It gives other packs a place to work on each tape track's sound, tracks 5 to 8 included, so a pack that puts effects on tape tracks can now reach all eight, and several such packs can do it at once. Those effects only run while the tape moves: with the tape stopped, none of them runs, so an echo's tail stops with the tape. It also lets such a pack see whether the mixer shows tracks 1 to 4 or 5 to 8. If none of your packs uses it, 22 does exactly what 21 did.

Version 22 has run on a unit, on open-field 0.54 with 51 packs and a small test pack that joined the stage: the test pack was called once for every block of sound while the tape played and not at all once it stopped, the duck page under shift + mixer showed all eight tracks, and there was no fault in the unit's log.

To go back, copy 8 tracks 21 over it: [its file is at commit `48afb1b`](https://github.com/LaP0573/open-field-packs/raw/48afb1b1e490d6cd734c33433badbb17d01f9f0f/8%20tracks.pack).

### For other packs: a stage for each tape track

The firmware mixes tracks 1 to 4 into the tape's sums, and 8 tracks adds 5 to 8 to them, all in one call: there was no place where a pack could work on one track's sound. Now any number of packs can join a stage there, the way `op1f_track_gain_join` takes the tracks' levels.

A pack declares `op1f_ext_stage_join` weak and calls it once, with its own card and a function of its own, `op1f_ext_stage_join(card, fn)` where `fn(shares)`, from any thread but the audio thread (its frame function is the usual place), the way the base's `op1f_tape_gain_join` takes them. It answers 1 when `fn` is on the list, 0 when the card or `fn` is missing or the list is full (8 functions). There is no leave: a pack with nothing to do returns at once. 8 tracks puts a line on the log with the pack's name when it joins.

8 tracks then calls every joined function in turn, in the order they joined, once every block, after it has made tracks 5 to 8 and before it adds them into the sums:

| What | Where it stands when `fn` runs |
| --- | --- |
| Tracks 5 to 8 | `shares` is `op1f_ext_share` itself: 4 tracks of 128 words (64 left, then 64 right, Q31), each track's share after its strip and the tape level, zeros for a track that added nothing. `fn` changes them in place; each function gets what the one before it left |
| Tracks 1 to 4 | In the firmware's own per-track buffers, after their strip and the tape level, and in the tape's sums, which hold nothing else yet. `fn` may change them there, and then adds what it changed into the sums itself |

After the last function 8 tracks adds the four shares into the sums, track 5 first. So `op1f_ext_share` stays exactly what 8 tracks put into the sums, the stages included, and a pack that takes a track's share back out of the sums takes out what went in. A track whose stage still sounds (an echo's tail after the track went quiet) counts as adding that block: its `op1f_ext_share_at` moves on.

The stages run on the audio thread, inside the tape mixer's call, and that call only runs while the tape moves: with the tape stopped, no stage runs. A pack that wants a tail to ring on after STOP has to play it from somewhere else. Nothing in a stage may wait: no log, no file, no division.

The base times every part a pack runs, but a stage falls inside the tape mixer's call, which counts as the unit's own tape. So 8 tracks times each stage's call itself, in the processor's cycles. A call that takes more than 290,000 cycles (the base's own limit for a stage) switches that stage off until the next start: 8 tracks no longer calls it, tracks 5 to 8 play on without it, the stages after it still run, and the log says so with the pack's name:

`ext stage: 'name' switched off until the next start: one call took N cycles, more than 290000; tracks 5 to 8 play on without it`

Other packs can read each stage's time, beside `op1f_ext_share`, all declared weak:

| Name | What |
| --- | --- |
| `op1f_ext_stage_joins` | How many stages joined |
| `op1f_ext_stage_card[k]` | The card of the pack whose stage joined at place `k` |
| `op1f_ext_stage_cycles[k]` | The cycles of place `k`'s call in the last block it ran in |
| `op1f_ext_stage_most[k]` | The most cycles one call of place `k` took since the start |
| `op1f_ext_stage_off` | Bit `k` set when place `k` was switched off |

`op1f_mixer_page` is one byte: not 0 while the mixer key is held on the mixer's levels page, when the knobs and the screen address tracks 5 to 8. A pack reads it, never writes it, and declares it weak.

## Version 21

Version 21 changes nothing you see or hear: its code is 20's, byte for byte. It offers one more name to other packs, `op1f_ext_params`: the level, pan and mute of tracks 5 to 8, kept the way the firmware keeps them for tracks 1 to 4. A pack that needs a track's mixer settings, say to bounce a track through its effects at the level it plays at, can now read them for all eight tracks. If none of your packs asks for it, 21 does exactly what 20 did.

`op1f_ext_params` is twelve 32-bit words. For track 5 + j (j from 0 to 3):

| Word | What it holds |
| --- | --- |
| `[j]` | The level, Q31: 0 to `0x7FFFFFFF` (full) |
| `[4 + j]` | The pan, Q31: `-0x40000000` (left) to `0x40000000` (right), 0 in the centre |
| `[8 + j]` | The mute gain: `0x7FFFFFFF`, or 0 while the track is muted |

Read them, never write them: the knobs, the mute keys, MIDI and loading a tape write them, and the tape's mix reads them every block. To set a level, call `op1f_track_level_set` (version 27, above). Each word is always whole, but the twelve can change between two reads, so read a track's three words once and use that copy for the whole job. Declare the name weak, so your pack still loads without 8 tracks or with 20 and older. The whole contract is the comment before `op1f_ext_params` in `build_b_mix.cpp`.

I've run 21 in atticusmas's emulator, op1emu, on open-field 0.40: none left out, no faults, and track 5's level and pan words moved step for step with the mixer's knobs. It hasn't been on a unit yet.

To go back, copy 8 tracks 20 over it: [its file is at commit `acd9f8e`](https://github.com/LaP0573/open-field-packs/raw/acd9f8e2d822a0fe57eed7f851c6a32735e7ca05/8%20tracks.pack).

## Version 20

Version 20 changes nothing you see or hear. 8 tracks draws the tape screen's time ruler higher than stock, on rows 150 to 159, to make room for the eight lanes. With open-field 0.40 (base 61) or newer it now tells the base where that ruler is, along with where the eight tracks are, so a pack that draws on the tape screen can find it. On an older open-field, 20 does exactly what 19 did.

Version 20 has run in an emulator of the unit on open-field 0.40, beside tape automation 11 and other packs that draw on the tape screen: none left out, no faults in the log. It hasn't been on a unit yet.

To go back, copy 8 tracks 19 over it: [its file is at commit `20ef3c2`](https://github.com/LaP0573/open-field-packs/raw/20ef3c20346484a08d3c9756a79e0c3211cf4455/8%20tracks.pack).

## Version 19

In disk mode, `track_5.wav` to `track_8.wav` hold their tracks' audio. Before 19 they came out empty, a file of 44 bytes with no sound ([issue #39](https://github.com/LaP0573/open-field-packs/issues/39)): the disk mode read a track's length from the tape's list of clips, and the clips of tracks 5 to 8 stand in a list of their own.

With a length, the files of tracks 5 to 8 reached a step of the disk mode that no build had run before: when it opens or closes a track file, it writes zeros past the file's end and frees the tape after it. For tracks 5 to 8 that step could wipe tracks 1 to 4 of the tape (a first build of this fix did, on a unit). In 19 the disk mode only reads tracks 5 to 8 and skips that step for them.

Don't copy a file onto `track_5.wav` to `track_8.wav` in disk mode: that import goes through the same step, it was never tried on a unit, and it is not supported.

Tried on a unit (OS 1.7.3, a macOS build of this fix on top of 8 tracks 14, Field Kit on macOS). The unit's map files and tape jsons were read in the bootloader's disk mode before and after each test, without writing to the unit:

- A tape with eight recorded tracks, exported twice: all eight files came out at their tracks' lengths with their audio, and the two exports were identical.
- A tape with tracks 3, 4, 5, 7 and 8 empty and two clips with a gap on track 6, exported twice: the empty tracks came out as 44-byte files, track 6 with both clips and silence between them, and the two exports were identical. In the same session, a tape that never had tracks 5 to 8 exported its four tracks whole.
- A tape exported while another tape was loaded on the unit: nothing of either tape changed.
- The cable pulled in the middle of an export, three times: no tape changed.
- The rebased build of 19 itself: the eight-track tape exported again, every file identical to the first export, and no file on the unit changed.

In every test the tapes' maps were unchanged, apart from two things that are meant to happen: stock frees the tape after a track's last clip, and 8 tracks records a checksum for a chunk of tracks 5 to 8 the first time it is read whole.

Two things these tests found that version 19 doesn't change (18 has them too):

- **Import only into the tape that is loaded on the unit.** Copying files onto `track_1.wav` to `track_4.wav` of another tape can overwrite that tape's `tape.json` with the loaded tape's: its tempo, mixer and the clips of tracks 5 to 8. The audio stays on the unit, but tracks 5 to 8 lose the clips that play it. A fix follows in a later version.
- After the cable is pulled in the middle of an export, the next export stalls until the unit is restarted. Nothing is lost.

To go back, copy 8 tracks 18 over it: [its file is at commit `5fa766f`](https://github.com/LaP0573/open-field-packs/raw/5fa766f3e9d35a8ac58e072d79c6256188fcc7b9/8%20tracks.pack).

## Version 18

Version 18 changes nothing you see or hear: the tape's mix is 17's to the bit. It keeps, every block, what each of tracks 5 to 8 adds to the tape's mix, as the firmware keeps it for tracks 1 to 4, so a pack that works on one tape track (an effect on a track, a meter) can work on 5 to 8 too. Three names: `op1f_ext_share` (for each of tracks 5 to 8, 64 left then 64 right samples, Q31, after the track's volume, pan and mute and the tape level), `op1f_ext_share_blocks` (a count of blocks) and `op1f_ext_share_at` (the block that last wrote each track). A pack reads them on the audio thread, in the block that wrote them, writes none of them, and declares them weak, so that it loads without 8 tracks. The whole contract is the comment before `op1f_mixer_ext` in `build_b_play.cpp`.

I've run 18 in atticusmas's emulator, op1emu, on open-field 0.36 (base 54) with seven other packs: all eight ran, none left out, no faults, and the block count went up while the tape played. The emulator's tape had nothing on tracks 5 to 8, so what each of them adds was checked on the computer only: block by block, the same as the tape's mix takes from it, and the mix the same as 17's. It hasn't run on a real unit yet.

To go back, copy 8 tracks 17 over it: [its file is at commit `1c44074`](https://github.com/LaP0573/open-field-packs/raw/1c44074e30733edd447ed96d781cb998b52ede7d/8%20tracks.pack).

## Version 17

Version 17 changes nothing you see or hear. It lets more than one pack at a time turn the tape tracks' levels down, which tape automation uses, and it tells the base where each of the eight tracks sits on the tape screen (base 55 or newer), so a pack that draws on the tracks finds them.

Version 17 has run on a unit, on open-field 0.36 with 32 packs, with tape automation's marks playing on tracks 2 to 6, and no fault in the unit's log.

To go back, copy 8 tracks 14 over it: [its file is at commit `16ecf72`](https://github.com/LaP0573/open-field-packs/raw/16ecf72f13c10a4a49ed119044cef5ed76110f38/8%20tracks.pack).

## Version 14

Version 14 changes nothing you see or hear. It lets another pack work on tracks 5 to 8: a pack that rewrites a tape in place, like atticusmas's speedlock (not out yet), can now change 5 to 8 along with 1 to 4, through the four names in the next section. If none of your packs uses them, 14 does exactly what 13 did, and your tapes stay as they are.

Version 14 has run on a unit, on open-field 0.33 with 28 packs. Picking, soloing and muting tracks 5 to 8, their levels in the mixer, a take on track 8 and its undo, and a restart all worked, with no fault in the unit's log, and the tape's tracks 5 to 8 came back as they were. No pack there called the four names; atticusmas ran them with speedlock on their own unit.

To go back, copy 8 tracks 13 over it: [its file is at commit `9952736`](https://github.com/LaP0573/open-field-packs/raw/99527361725810383b410ae908679955861253ec/8%20tracks.pack).

## For other packs: tracks 5 to 8 through four names (version 14)

Version 14 offers four names to every pack, so a pack that rewrites a tape in place (speedlock, which locks the tape's varispeed in) can take tracks 5 to 8 with tracks 1 to 4. Nothing of 8 tracks calls them: with no pack that asks for them, version 14 does what version 13 does. The interface stays 2: nothing that was there changed its meaning.

| Name | What it is |
| --- | --- |
| `op1f_ext_api` | A word: 1. A later meaning of the names below takes a new number |
| `op1f_ext_map(record, track)` | The map of track 5 + `track` (0 to 3) in undo record `record` (0 to 7): 969 chunk numbers, `0xFFFF` for none. The live record is the firmware's own index. The pointer is good until the next snapshot or tape load moves the records: read it in the same pass of the main loop. 0 for an argument out of range |
| `op1f_ext_quiet()` | 1 when a change of these maps crosses nothing of 8 tracks: a tape is open, no take is being recorded, the cache holds tracks 5 to 8, and no slot of the cache waits to be written back (just after a take stops, its last chunks still do) |
| `op1f_ext_put(track, chunk, physical)` | The live record's entry of track 5 + `track` at `chunk` made `physical` (`0xFFFF` for none), the way the firmware's map setter does it for tracks 1 to 4: the chunk that was there loses the live record's bit (unless it is none or the same), the new one gains it and its sum is unknown until its next whole read (unless it is none), and the map is marked for saving. 0, or -1 when an argument is out of range or it is not quiet (then nothing changed) |

How a pack uses them, the same way the firmware's own edits change tracks 1 to 4:

1. On the main loop (where the tape service and the firmware's edits run), while `op1f_ext_quiet()` answers 1, read the live record's maps.
2. Take free chunks on the firmware's reference bytes (a byte of 0, given the live record's bit, as its allocator does; 8 tracks takes its own from the top of the tape) and write the new audio there. Never write a chunk an undo record holds.
3. In one pass of the main loop, while `op1f_ext_quiet()` still answers 1:
   1. the firmware's `take_snapshot_ex` (8 tracks copies the maps of tracks 5 to 8 into the new record, so the firmware's undo takes them back);
   2. set the reference byte of every chunk taken in step 2 to the new live record's bit alone. The snapshot gives every chunk that has the old live bit the new bit as well, so a chunk taken before it keeps the old record's bit too, and after an undo of the change it would stay taken until the tape is loaded again. (Or take the chunks after the snapshot, in this same pass.)
   3. `op1f_ext_put` for every entry that changes;
   4. the firmware's map flush: 8 tracks writes the file of tracks 5 to 8 first, then the firmware's;
   5. the firmware's `invalidate_range` over the frames of every chunk that changed, as its undo does after it moves the maps: the cache reads them again, so the old audio stops playing, and a later take on tracks 5 to 8 there does not write the old audio back.

Undo and redo need nothing more: the maps of tracks 5 to 8 follow the firmware's undo index, as they always have.
