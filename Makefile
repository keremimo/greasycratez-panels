# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# GreasyCratez Panels: companion screens on the Sample Plugin SDK (sdk/, a submodule).
#   make fetch      the effects (effects.txt) and inMusic's SDK into build/upstream, to check and preview against
#   make json       panels/*/screen.json again, from the effects' own parameter lists
#   make check      every parameter on its panel once, screen.json up to date
#   make pictures   every page of every panel, run against the real effect on this computer: pictures/
#   make package    dist/<Effect> Panel/, the folders for the MPC Sample (Melodee: Melodee/Plugin Screens/ on the card)
#   make zip        dist/GreasyCratez-Panels-<version>.zip
VERSION := 0.2.0
PANELS := $(patsubst panels/%/panel.cpp,%,$(wildcard panels/*/panel.cpp))
OWN := MoodRing
# on the kit: all but the ones with code of their own
KITTED := $(filter-out $(OWN),$(PANELS))
AARCH64_CXX ?= zig c++ -target aarch64-linux-gnu.2.17
PYTHON ?= python3
FLAGS := -std=c++20 -O2 -fPIC -fno-exceptions -fno-rtti -Wall -Wextra -Werror -Isdk/include
LIB := $(FLAGS) -shared -fvisibility=hidden
KIT := kit/panel.h kit/fonts.h sdk/include/sample_companion.h sdk/include/sample_screen.h
UP := build/upstream
.SECONDEXPANSION:
.SECONDARY:

all: $(PANELS:%=build/%/panel.so)

fetch:
	sh tools/fetch.sh

build/%/panel.so: panels/%/panel.cpp $(KIT) $$(wildcard panels/%/*.h)
	@mkdir -p $(@D)
	$(CXX) $(LIB) $< -o $@
build/%/describe.tsv: panels/%/panel.cpp tools/describe.cpp $(KIT)
	@mkdir -p $(@D)
	$(CXX) $(FLAGS) $< tools/describe.cpp -o build/$*/describe
	build/$*/describe > $@
build/%/params.tsv: tools/params.cpp tools/native.sh $(UP)/%/.tag
	sh tools/native.sh $* params
build/%/effect.so: tools/native.sh $(UP)/%/.tag
	sh tools/native.sh $* effect

json: $(PANELS:%=build/%/params.tsv)
	for p in $(PANELS); do $(PYTHON) tools/panel.py json $$p build/$$p/params.tsv $(VERSION) > panels/$$p/screen.json || exit 1; done

check: $(PANELS:%=build/%/params.tsv) $(KITTED:%=build/%/describe.tsv)
	@for p in $(KITTED); do $(PYTHON) tools/panel.py check $$p build/$$p/params.tsv build/$$p/describe.tsv > build/$$p/places.txt \
	  && $(PYTHON) tools/panel.py json $$p build/$$p/params.tsv $(VERSION) | diff -q - panels/$$p/screen.json > /dev/null \
	  && echo "$$p ok" || { echo "$$p: failed (or screen.json out of date: make json)"; exit 1; }; done
	@for p in $(filter $(OWN),$(PANELS)); do $(PYTHON) tools/panel.py json $$p build/$$p/params.tsv $(VERSION) | diff - panels/$$p/screen.json > /dev/null && echo "$$p ok (screen.json)" || { echo "$$p: screen.json out of date: make json"; exit 1; }; done

preview:
	$(MAKE) -C sdk build/sample-preview build/sample-companion-helper

pictures: preview $(PANELS:%=build/%/panel.so) $(PANELS:%=build/%/effect.so)
	@for p in $(PANELS); do sh tools/pictures.sh $$p || exit 1; done

# Random use at every size with the sanitizers, then every control on the real effect.
build/%/stress: panels/%/panel.cpp tests/stress.cpp $(KIT)
	@mkdir -p $(@D)
	$(CXX) -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -Isdk/include $< tests/stress.cpp -o $@
build/%/speed: panels/%/panel.cpp tests/stress.cpp $(KIT)
	@mkdir -p $(@D)
	$(CXX) -std=c++20 -O2 -Isdk/include $< tests/stress.cpp -o $@
test: check pictures $(PANELS:%=build/%/stress)
	@for p in $(PANELS); do printf '%s: ' $$p; build/$$p/stress $$(grep -c index panels/$$p/screen.json) 4000 || exit 1; case " $(OWN) " in *" $$p "*) ;; *) $(PYTHON) tests/edits.py $$p || exit 1;; esac; done
speed: $(PANELS:%=build/%/speed) $(PANELS:%=build/%/params.tsv)
	@for p in $(PANELS); do printf '%s: ' $$p; build/$$p/speed $$(grep -c index panels/$$p/screen.json) 3000 || exit 1; done
.PHONY: test speed

package: $(PANELS:%=package-%)
package-%: $(KIT)
	@mkdir -p "dist/$* Panel"
	$(AARCH64_CXX) $(LIB) -s panels/$*/panel.cpp -o "dist/$* Panel/screen-aarch64.so"
	cp panels/$*/screen.json "dist/$* Panel/"
	{ cat LICENSE; for f in kit/fonts/OFL*.txt; do printf '\n--- %s ---\n\n' "$$f"; cat "$$f"; done; } > "dist/$* Panel/LICENSE"

zip: package
	cd dist && zip -qr -FS GreasyCratez-Panels-$(VERSION).zip $(PANELS:%="% Panel")

clean:
	rm -rf $(filter-out build/upstream,$(wildcard build/*)) dist

.PHONY: all fetch json check preview pictures package zip clean

fonts:
	$(PYTHON) kit/fonts.py kit/fonts.h small:kit/fonts/BarlowSemiCondensed-Medium.ttf:12:0 label:kit/fonts/BarlowSemiCondensed-SemiBold.ttf:13:1 value:kit/fonts/BarlowSemiCondensed-SemiBold.ttf:15:0
	sed -i.bak 's/kit::Glyph/Glyph/;s/kit::Font/Font/' kit/fonts.h && rm kit/fonts.h.bak
	PYTHON=$(PYTHON) sh tools/wordmarks.sh
	$(PYTHON) panels/MoodRing/fonts.py
.PHONY: fonts
