<!-- SPDX-License-Identifier: MIT -->
# Writing a panel

1. Add the effect and its newest release tag to `effects.txt`, then `make fetch`. Use the tag, not the default branch:
   a repository's `main` can be older than its release.
2. Make `panels/<Effect>/panel.cpp`. `panels/Wubz/panel.cpp` is a short one to start from.
   - An enum of the parameters in the effect's own order (`src/*_params.h`), `Params` last. A handle is the index.
   - A `Theme`: the colours and knob from the effect's `tools/make_skin.py`, the board's from `tools/bent_spec.py`.
   - The pages: up to four rows of three controls, with each row's share of the height (220 at most, the banner included).
   - A `Spec`, and `KIT_PANEL(spec)`.
3. `make json`, then `make test PANELS=<Effect>` and `make pictures PANELS=<Effect>`. Look at every picture.

| Control | For |
|---|---|
| `knob` | a continuous value |
| `choice` | two or three words |
| `list` | more positions: shows the effect's word for the one picked |
| `toggle` | on / off |
| `foot` | a footswitch, with a lamp or without. `foot_off`: its lamp is lit while the switch is off, for a bypass |
| `wordmark_of` | the effect's name, in the font the Theme gives |

A page is `Side::Face` (the pedal), `Dark`, `Board` (the bends) or `Dips` (sixteen switches from the Spec). It can have
a `banner`, a picture above its rows, and a `backdrop` behind them. Draw only what the parameters say, with the effect's
own formula. `bars` and `bar_count` are a ready banner: consecutive parameters as bars, for steps. `programs` gives the
wheel the effect's programs. The Theme's `art` draws a band, dome, lines, rings or frame behind the face's last row.

`Side::Files` with a `Files` shows a plug-in's own file list: the lines, their keys, and the keys to go up, back and on.
`Side::Steps` with a `Steps` shows rows of eight switches.

A dip switch with the handle -1 is an empty place. A panel with many pages can give the Spec a `jump`: Shift + wheel
then goes that many pages a click.

A wordmark's font, size and letters are a line in `panels/wordmarks.txt`; `make fonts` draws it into
`panels/<Effect>/wordmark.h`.

A row of 54 pixels or more shows every knob's value; a lower one shows only the row in hand's.

A parameter that does not belong on the panel goes in `panels/<Effect>/left-out.txt` with its reason. Anything else
missing, or shown twice, fails `make check`. A line `#A-B name: reason` also keeps
the parameters A to B out of screen.json, for a plug-in with more than the 512 a panel can list. `picture-steps.txt` sets values for the pictures.
