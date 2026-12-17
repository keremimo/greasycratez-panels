<!-- SPDX-License-Identifier: MIT -->
# GreasyCratez Panels

Screens for [GreasyCratez](https://github.com/GreasyCratez)'s MPC effects on the MPC Sample. The effects stay as
GreasyCratez releases them. Each panel is installed beside its effect and reads its parameters through the host, with
the [Sample Plugin SDK](https://github.com/keremimo/sample-plugin-sdk)'s companion format.

| Wubz | Squashz | Vinylz | GenLoss | Phatz |
|---|---|---|---|---|
| ![Wubz](pictures/Wubz/1.png) | ![Squashz](pictures/Squashz/1.png) | ![Vinylz](pictures/Vinylz/1.png) | ![GenLoss](pictures/GenLoss/1.png) | ![Phatz](pictures/Phatz/1.png) |

Every page is in [pictures/](pictures).

## Panels

| Effect | Made for | Pages | Push |
|---|---|---|---|
| [Wubz](https://github.com/GreasyCratez/Wubz), LFO-swept low-pass | 0.1.0 | PEDAL, DECK, BENT | Tap |
| [Squashz](https://github.com/GreasyCratez/Squashz), compressor | 0.2.0 | PEDAL, DECK, BENT | Bypass |
| [Vinylz](https://github.com/GreasyCratez/Vinylz), vibrato and chorus | 0.1.2 | PEDAL, HIDDEN, DIPS, BENT, MIDI | Tap / Hold |
| [GenLoss](https://github.com/GreasyCratez/GenLoss), tape machine | 0.3.1 | PEDAL, HIDDEN, DIPS, BENT, MIDI | Aux |
| [Phatz](https://github.com/GreasyCratez/Phatz), multi-effect | 0.1.1 | PATCH, CHAIN, BP FILTER, DISTORTION, MM FILTER, FLANGER EQ COMP, LFO 1 + 2, X/Y PAD, BENT | PATCH: randomize. BP FILTER, DISTORTION, MM FILTER: that module on or off. Others: master on or off |

## Controls

| On the full page | |
|---|---|
| Minus / Plus | page |
| Wheel | row. On DIPS the switch, on PATCH the patch |
| K1 K2 K3 | the row's left, centre and right control |
| Push | the switch in the table above. On DIPS, flips the switch in hand |

On an effect chain the panel is the strip under the slots: K1-K3 turn the row last in hand, and the host keeps the
rest. A white dot marks where a pot sits while it has not reached its control's value.

## Install (Melodee)

1. The effect's release folder, `GreasyCratez - VST - <Effect>`, in `Melodee/Plugins/` on the card.
2. `<Effect> Panel/` in `Melodee/Plugin Screens/`.

If a later release of an effect moves or renames a parameter, the host shows its own pages instead and says why in
`Melodee/Plugin Screens/problems.txt`.

## Build

```sh
git clone --recursive <this repository>
make fetch        # the effects at the releases in effects.txt, and inMusic's SDK, for checks and pictures
make test         # parameters, random use with sanitizers, every control on the real effect
make pictures
make package      # dist/<Effect> Panel/ for the MPC Sample; zig, or AARCH64_CXX
```

[kit/README.md](kit/README.md) says how a panel is written, [docs/DESIGN.md](docs/DESIGN.md) why it is done this way.

## Licence

MIT. The looks come from GreasyCratez's own skins, also MIT. Fonts: Barlow Semi Condensed, Archivo Black and Jura, SIL
OFL 1.1 ([kit/fonts](kit/fonts)).
