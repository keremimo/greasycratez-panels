// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// Prints an effect's own parameter list, from its source (EFFECT, a macro: the .cpp to include; EFFECT_CLASS): one line
// each, "name <tab> positions - 1 (0: continuous)", after a line with the plug-in's name, vendor, unique ID, version.
#include EFFECT
#include <cstdio>
int main() {
    static EFFECT_CLASS effect;
    for (int i = 0; i < effect.numParams(); ++i) {
        const mpc::Param& p = effect.param(i);
        int steps = 0;
        if (p.kind == mpc::Param::Kind::Bool) steps = 1;
        if (p.kind == mpc::Param::Kind::Choice) steps = int(p.choices.size()) - 1;
        if (p.kind == mpc::Param::Kind::Int) steps = int(p.max - p.min);
        std::printf("%s\t%d\n", p.name.c_str(), steps);
    }
}
