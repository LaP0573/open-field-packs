# lfo

Four LFOs on one sound, all running at once, on synth and drum sounds. They sit in the sound's own LFO list as one more kind, called **ufo**. Each of the four is a stock LFO with its stock page, so you already know how they work.

## Turn it on

`shift` + `T4`

1. Hold `shift` and press `T4`: the sound's LFO list, as always.
2. Pick **ufo**. It sits between tremolo and value.
3. Press `T4`: four UFOs over a moon.

The LFO the sound had is the one under the searchlight. The other three run beside it.

![The LFO list, with ufo in it](manual/list.png)

> Pick any other kind in the list and the sound goes back to one LFO. The other three are kept: pick ufo again and they come back as you left them, over a restart too.

## The UFO page

`T4`

- `blue` the first UFO
- `ochre` the second
- `grey` the third
- `orange` the fourth

Each knob is one LFO.

| On a knob | What it does |
| --- | --- |
| turn | Changes that LFO's kind: none, tremolo, value, random, element, midi or velocity. A new one starts on the stock defaults. |
| tap | That LFO takes the searchlight and its stock page opens. Nothing happens on an empty UFO. |
| hold | Switches it off (the UFO lands) or back on. |
| `shift` + turn | Moves it one place. Only the order on screen changes: all four always run side by side. |

![The UFO page: four LFOs over a moon](manual/ufos.png)

## One LFO's page

`T4`

`T4` on the UFO page opens the stock page of the LFO under the searchlight, knobs and all. A tap on a knob moves the searchlight to that LFO and opens its page. On value, for example, `blue` sets the speed, `ochre` the amount, `grey` the destination and `orange` the parameter.

`T4` again brings you back to the UFOs.

## Saved sets

hold `T4`

- `blue` scroll, tap to load
- `ochre` tap to rename
- `grey` tap to save the four you're on
- `orange` hold to delete

Hold `T4` for about half a second on the UFO page. `T4` loads the set under the cursor too.

A set keeps all four LFOs: their kinds, which ones are on, their knobs, the wagon each one turns, and their order on screen. Loading one leaves the searchlight where it is. A new save takes the first free slot, named "lfo" and its number.

![The list of saved sets](manual/saved.png)

> Saved sets are files, 64 slots, in the **lfo** folder in disk mode. Copy them to your computer or swap them with friends.

## With fx train

On a sound that's on fx train's **train**, with at least two wagons carrying an effect, an LFO's FX destination steps through the wagons, one per click. A small wagon in the knob's colour shows which one it moves, and the effect's parameter name shows over the knob.

On a sound that isn't on train, the FX destination is stock.

## Good to know

- Each sound keeps its own four, on every synth and drum slot.
- `T1` to `T3` leave the UFO page. `T3` shows the sound's effect page, or the train when the sound is on train.
- With fx train on the unit, a saved synth sound carries its four LFOs in the sound file. Drum sounds keep their four on the unit, one set per drum slot. Without fx train, a sound file carries only the LFO under the searchlight.
- Without the pack, `T4` is stock again. A sound that was on ufo plays the LFO under the searchlight, as it was saved. Your saved sets stay on the disk.
- Sounds you set up with lfo 11 come back on ufo by themselves, all four as they were.
- Drum sounds need open-field 0.19 or later. On 0.17 and 0.18 it works on synth sounds only, and older releases leave it out (the start screen counts it as left out).
