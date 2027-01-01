// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// Prints a plug-in's own parameter list, from its source (PANEL_SOURCE, a macro: the .cpp to include; PANEL_CLASS): one
// line each, "name <tab> positions - 1 (0: continuous)". With an argument each line goes on with the kind (F number, I
// whole number, B switch, C choice), the default from 0 to 1, a choice's words with | between them, and
// "blank".
#include PANEL_SOURCE
#include <cstdio>
int main(int count, char**) {
    static PANEL_CLASS effect;
    mpc::Plugin& any = effect; // one class keeps its formatValue private
    for (int i = 0; i < effect.numParams(); ++i) {
        const mpc::Param& p = effect.param(i);
        int steps = 0;
        char kind = 'F';
        if (p.kind == mpc::Param::Kind::Bool) steps = 1, kind = 'B';
        if (p.kind == mpc::Param::Kind::Choice) steps = int(p.choices.size()) - 1, kind = 'C';
        if (p.kind == mpc::Param::Kind::Int) steps = int(p.max - p.min), kind = 'I';
        std::printf("%s\t%d", p.name.c_str(), steps);
        if (count > 1) {
            std::printf("\t%c\t%.4f\t", kind, p.max > p.min ? double((p.def - p.min) / (p.max - p.min)) : 0.0);
            for (size_t k = 0; k < p.choices.size(); ++k) std::printf("%s%s", k ? "|" : "", p.choices[k].c_str());
            // "blank" when the plug-in writes nothing for it wherever it stands: a place on a touch plate
            bool blank = kind == 'F' || kind == 'I';
            for (float at : {p.min, p.def, (p.min + p.max) / 2, p.max}) {
                std::string text = "?";
                if (!any.formatValue(i, at, text) || text.find_first_not_of(' ') != std::string::npos) blank = false;
            }
            std::printf("\t%s", blank ? "blank" : "");
        }
        std::printf("\n");
    }
}
