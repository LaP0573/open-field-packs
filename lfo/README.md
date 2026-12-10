# lfo

Four LFOs on one sound, all running at once, on synth and drum sounds. They sit in the sound's own LFO list as one more kind, called **ufo**. Each of the four is a stock LFO with its stock page, so you already know how they work.

## Turning it on

- **Shift + T4** opens the sound's LFO list, as always. **ufo** is in it, between tremolo and value. Pick it.
- **T4** now shows the four LFOs as four UFOs over a moon. The LFO the sound had becomes the one under the searchlight, and the other three run beside it.
- On a sound that isn't on ufo, T4 is the stock LFO page. Nothing changes there.
- Pick any other kind in the list and the sound goes back to one LFO. The other three are kept: pick ufo again and they come back as you left them. That holds over a restart too.

It works the same on drum sounds.

## On the UFO page

- **T4**: the stock page of the LFO under the searchlight. T4 there brings you back to the UFOs.
- **Hold T4** (about half a second): your saved sets (below).
- **Shift + T4**: the LFO list, as on any sound.
- T1 to T3 leave the page. T3 shows the sound's effect page, or the train when the sound is on fx train's **train**.

The knobs:

- **Turn**: change that LFO's kind: none, tremolo, value, random, element, midi or velocity. A new one starts on the stock defaults.
- **Tap**: that LFO takes the searchlight and its stock page opens. On an empty UFO, nothing happens.
- **Hold**: switch it off (the UFO lands) or back on.
- **Shift + turn**: move it one place. This only changes the order on screen: all four always run side by side.

## Each LFO's page

It's the stock page, knobs and all. On value, for example: blue sets the speed, ochre the amount, grey the destination, red the parameter.

With fx train on the unit, on a sound that's on **train** with at least two wagons carrying an effect, the FX destination steps through the wagons, one per click. On a sound that isn't on train, it's stock. A small wagon in that knob's colour shows which one it moves, and the effect's parameter name shows over the knob.

## Saved sets

**Hold T4** on the UFO page for the list. Blue scrolls, tap blue or press T4 to load, tap ochre to rename, tap grey to save the four you're on, hold red to delete. A new save takes the first free slot, named "lfo" and its number. Each row shows the set's four kinds in their knob colours.

A set keeps all four LFOs: their kinds, which ones are on, their knobs, the wagon each one turns, and their order on screen. Loading one leaves the searchlight where it is.

Saved sets are files, 64 slots, in the `lfo` folder in disk mode. Copy them to your computer or swap them with friends.

## Your sounds

- Each sound keeps its own four, on every synth and drum slot.
- Sounds you set up with lfo 11 come back on ufo by themselves, all four as they were.
- With fx train on the unit, a saved synth sound carries its four LFOs in the sound file. Drum sounds keep their four on the unit, one set per drum slot. Without fx train, a sound file carries only the LFO under the searchlight.

## Without the pack

T4 is stock again. A sound that was on ufo plays the LFO under the searchlight, as it was saved. Your saved sets stay on the disk.

## What it needs

open-field 0.19 or later for drum sounds. On 0.17 and 0.18 it works on synth sounds only, and older releases leave it out (the start screen counts it as left out). The start screen shows the release: `1.7.3 - open-field 0.19`.

Extra values (version 14, below) need open-field 0.44 or later. On older releases 14 works as 13 did.

## Version 17

New in 17: with **LIGHT VISUALS** on (the setting from 15), the UFO page draws each kind of LFO as it moves, from the real values where lfo can read them. With the setting off, the page is as in 16. Everything of 16 is in it.

What each UFO shows in the light look:

- **Value** and **tremolo**: a wave that scrolls at the LFO's rate, thick when slow and thin when fast, as deep as its amount. Value keeps in step with the real LFO where lfo can read it.
- **Random**: a line of held steps at its rate. The steps are the page's own, not the values the sound gets.
- **Element**: a trace of what its source gives, the newest at the top.
- **Velocity**: a bar for each note, as wide as its velocity, held until the next note.
- **Midi**: four bands with the unit's four CC values as they come in.

Element and velocity take their values from synth sounds only. On a drum sound they show a straight line.

In the light look a UFO that's switched off now says NONE, and a midi LFO says CC 1-4.

To read element and velocity, 17 hooks two more places in the unit's firmware. They do something only while the light page shows such an LFO. The rest of the time they go straight on to the firmware.

The new drawing is the work of the contributor who made 15's light page. Thank you.

Version 17 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46 and the other packs: each kind of LFO on the light page, the setting off and on, a restart. On the envelope source the element trace swung out with each note and came back after it; the other sources weren't tried there. The emulated unit had its keyboard velocity off, so every note came at one velocity and velocity showed one width.

To go back, copy lfo 16 over it: [its file is at commit `aa4c26e`](https://github.com/LaP0573/open-field-packs/raw/aa4c26eb96017a7131ed70299601434269ae92e7/lfo.pack). Version 16 reads 17's sounds and saved sets as its own.

## Version 16

New in 16: picking another engine or effect on a sound now clears the extra values of all four UFOs, not just the one under the searchlight. Everything of 15 is in it.

Up to 15, when you changed a sound's engine or effect, the UFO under the searchlight lost its extra value, but the other three kept theirs by number and moved whatever value had that number on the new engine or effect. 16 remembers what each choice was made on. Pick another engine and the UFOs' engine extra values go; pick another effect and their effect extra values go. A UFO on one of the engine's extra values keeps it when you only change the effect, and the other way round. Pick again on the new one if you want it.

Loading a sound doesn't count as a change: the choices saved with it come back with its engine and effect.

One kind of engine change it can't see. Every pack engine plays on the unit's DSYNTH (on a drum sound, on the drum sampler), and open-field doesn't tell a pack which pack engine a sound plays. So going from one pack's engine to another's, even by way of DSYNTH or the drum sampler, looks like no change, and there the three UFOs keep their numbers, as in 15. A change to or from any other of the unit's engines is seen, and so is any change of effect, a pack's or the unit's.

Version 16 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46, fx train 30 and a test pack with extra values on its engine and its effect. A UFO on one of the effect's extra values moved it from off the searchlight; after the effect was changed to SPRING and back, it moved nothing, and its page showed MIX, the last plain parameter. No faults in the log, before and after a restart.

To go back, copy lfo 15 over it: [its file is at commit `4743d95`](https://github.com/LaP0573/open-field-packs/raw/4743d952bf8b2f4e7b25250bab1583c73b64026a/lfo.pack). Version 15 reads 16's sounds and saved sets as its own.

## Version 15

New in 15: a setting for a lighter UFO page, and three fixes. Everything of 14 is in it.

The setting is **LIGHT VISUALS**, off at first. In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to **LFO** and press it; the red knob turns it on or off, T1 goes back. It switches without a restart.

On, the UFO page takes a simpler look a contributor made: each UFO's wave, with the name of its kind. Off, the page is as in 14.

The fixes:

- A tap on a knob opens that LFO's stock page only after a clean press. A tap straight after you turned the same knob no longer opens it. This guard is the contributor's.
- On another pack's effect page, opened from fx train's train, lfo no longer catches your knob turns. The contributor reported it.
- With open-field 0.46 (a change in open-field itself, not in lfo), turning a knob on the UFO page no longer flashes the stock LFO page for a moment.

lfo also draws less while its page isn't on screen.

Version 15 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46, the setting off and on.

To go back, copy lfo 14 over it: [its file is at commit `1d71d7c`](https://github.com/LaP0573/open-field-packs/raw/1d71d7c18d386cbf6cbcdfc2edff68024bf155e4/lfo.pack).

## Version 14

New in 14: each of the four UFOs keeps its own extra value.

Since open-field 0.44 the LFO page (T4) can move the extra values of a pack's engine or effect: on a value, element or velocity LFO, turn the red knob past the last parameter, and on a random LFO tap red past the last one. The page shows the value's name. Up to 13 that choice belonged to the sound, so it went with the searchlight to whichever UFO was under it. Now each UFO keeps its own. Put one UFO on an extra value of the engine and another on an extra value of the effect, and both keep moving their own, wherever the searchlight is.

To give a UFO one, tap it so it takes the searchlight, then pick the extra value on its page with the red knob as above. Move the searchlight on and the UFO keeps it. Turning a UFO to another kind clears its choice.

With fx train, on a sound that's on **train**, a UFO moves an effect's extra value only while its FX destination is the same wagon as the UFO under the searchlight. Pointed at another wagon, it moves nothing.

If you change the sound's engine or effect, the UFO under the searchlight loses its choice, as the LFO page always does. The other three keep theirs by number: on the new engine or effect they move the extra value with that number, if it has one. Pick again if that's not what you want.

The choices stay with the sound over a restart, and in a saved synth sound file when fx train is on the unit. A saved set doesn't carry them: loading a set clears all four, because a set can land on a sound whose engine has no extra values.

Version 14 has run in atticusmas's emulator, op1emu, not on a unit, with fx train 29 and a test pack with extra values on its engine and its effect. On open-field 0.44 and 0.45: one UFO on an engine value, another on an effect value, each moved its own with the searchlight on either of them, and both choices came back after saving and loading the sound and after a restart. On 0.43 it ran as 13. No faults in the log.

To go back, copy lfo 13 over it: [its file is at commit `6a54c23`](https://github.com/LaP0573/open-field-packs/raw/6a54c23203aba1e416b81c8c85911b6c5e8ff2b8/lfo.pack). Version 13 reads 14's sounds and saved sets. The UFOs off the searchlight lose their extra value.

## Version 13

New in 13: lfo leaves more of the unit's working memory free.

lfo carries three pictures: the UFO page, the list of saved sets and the save screen. Up to 12 all three were loaded at the start, so they held their share of the unit's working memory from power-on, whether you opened them or not. 13 loads each one the first time you open its page and keeps it until the next start, and a unit that never opens them never loads them. On my unit that left about 1.5 MB more free after a start. With many packs the unit can run short of that memory: since open-field 0.32 the base tops it up instead of the unit stopping, and 13 gives it more room to begin with.

The first time you open the UFO page after a start, a blank page named ufo can show for a frame while the picture loads. Everything else looks and works as in 12.

It needs the same open-field releases as 12, and your sounds and saved sets stay as they are.

Version 13 has run on a unit with 14 packs, fx train 22 and a test build of open-field with the memory top-up that went into 0.32: after a start 8,605 KiB were free, against 7,127 KiB with 12 on the same unit. The UFO page and the saved sets list loaded their pictures the first time they were opened. No faults in the unit's log.

On open-field 0.32 with fx train 23 I've run it in atticusmas's emulator, op1emu, not on a unit: the three pictures each loaded the first time their page opened, a synth and a drum sound went on ufo, a set was saved and loaded, and the synth came back on ufo after a restart. No faults in the log.

To go back, copy lfo 12 over it: [its file is at commit `22c44da`](https://github.com/LaP0573/open-field-packs/raw/22c44dab04866ec1b7c69e4dc4b2827d95360843/lfo.pack). Version 12 reads 13's sounds and saved sets as its own.

## Version 12

Version 12 has run on a unit, with fx train on it and without: a synth sound and a drum sound on ufo, the keys above, a save, another kind and back, a restart, and an lfo 11 sound coming back on ufo.

Not tried on a unit yet: the midi kind's choice of wagon (it needs a controller), a saved sound file bringing its four LFOs back when loaded (synth, with fx train), and a drum sound saved to a file and loaded again.
