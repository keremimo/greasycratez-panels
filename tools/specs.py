# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""What tools/make_panels.py does not see in a skin, by plug-in. Every key is optional:

    art      the banner: a box in the skin, (x0, y0, x1, y1), or (tab, box). at(x, y, width) is one of the banner's own
             shape with its left edge at x and its middle at y. Without it: the name on the title strip
    high     the banner's height on the page
    face, dark, pick, dpick, board, led   colours as hex: the first page's, the others', what is lit on each, the bent
             board's, the lamp's. Without them: the skin's own
    cap      the knobs: black, silver, cream, white, gold or a hex colour
    push     the parameter on the Push switch (an effect's on/off without it)
    main     an instrument's three controls under the sound's name
    tabs     {the skin's tab: a better name}
    pages    [(tab, [names])] by hand, before the skin's own tabs take what is left. Names may hold * and ?
    more     [(tab, [names])] of parameters the skin has on no tab, after them
    out      {name: why it is not on the panel}
    labels   {name: a shorter label}
    most     controls on a page, 9 or 12
    unplaced why the parameters on no page of the skin are left out
    files    False: no page for the plug-in's file list
    banks    True: its Bank knob picks files, though it has no list of them
"""

def at(x, y, w):
    h = w * 74 / 320
    top = max(0, round(y - h / 2))
    return (x, top, x + w, round(top + h))

ART = {
    # effects: where the pedal says its name
    'Abbotz': at(260, 440, 400), 'Ammonitez': at(520, 73, 320), 'Anchorz': at(15, 100, 700), 'Barkz': at(100, 500, 480), 'Bobbinz': at(50, 320, 300),
    'Centz': at(120, 440, 380), 'Clankz': at(170, 485, 430), 'Coconutz': at(250, 68, 400), 'Contrailz': at(20, 480, 740), 'Cryoz': at(20, 490, 330),
    'Doppelz': at(50, 420, 330), 'Dotz': at(40, 72, 450), 'Fangz': at(20, 90, 700), 'Fieldz': at(250, 190, 450), 'Flintz': at(40, 455, 350),
    'Fridgez': at(20, 505, 740), 'Grainz': at(110, 75, 380), 'HelheimOverMod': at(10, 50, 440), 'HelheimVastz': at(10, 50, 440), 'Hivez': (12, 6, 440, 60),
    'Honkz': at(60, 110, 520), 'Karaokez': at(50, 70, 600), 'Keyz': at(60, 300, 560), 'Knotz': at(190, 274, 430), 'Lagz': at(60, 490, 400),
    'Loomz': at(90, 405, 330), 'Mantaz': at(35, 303, 350), 'Mimicz': at(80, 90, 340), 'Moonbitz': at(60, 505, 360), 'NotchzFX': (30, 0, 430, 50),
    'Novaz': at(60, 500, 420), 'Oxidez': at(30, 448, 350), 'Petz': at(30, 440, 520), 'Rapidz': at(90, 400, 400), 'Reveriez': at(330, 480, 470),
    'Ripplez': at(110, 335, 340), 'Sixteenz': at(150, 500, 500), 'Snipz': at(40, 400, 320), 'Soloz': at(40, 335, 580), 'Stairz': at(130, 405, 480),
    'Staticz': at(400, 105, 460), 'Stormz': at(270, 425, 350), 'Synthz': at(80, 260, 400), 'Tritopz': at(110, 365, 340),
    # instruments with their name elsewhere than at the left of the strip
    'Charonz': at(60, 115, 420), 'ChipCore': (8, 4, 388, 62), 'Covenz': at(350, 115, 330), 'Crystalz': at(900, 315, 330), 'Drumz': at(250, 420, 700),
    'Duskz': at(20, 556, 330), 'Etchez': at(440, 40, 400), 'Formantz': at(200, 44, 370), 'Giantz': (930, 2, 1250, 62), 'Juicez': at(1040, 275, 210),
    'Mammothz': at(930, 588, 330), 'Oraclez': (930, 4, 1260, 64), 'Orpheuz': (940, 2, 1278, 60), 'Patchz': (940, 4, 1262, 66), 'Pinz': (650, 20, 970, 84),
    'Pondz': at(460, 56, 350), 'Randomizer': at(440, 40, 400), 'Roadcasez': (570, 6, 890, 66), 'SampleMayhemz': (24, 14, 264, 78), 'Scenez': (1090, 8, 1268, 90),
    'Sorrowz': at(520, 320, 260), 'Speckz': at(40, 53, 360), 'Spherez': (480, 556, 800, 628), 'Sporez': at(960, 55, 300), 'Spurz': at(300, 250, 700),
    'Stationz': (20, 8, 380, 100), 'Summerz': (790, 8, 1250, 94), 'Terminalz': (930, 8, 1250, 70), 'Thereminz': at(20, 500, 900), 'Thingz': at(210, 235, 420),
    'Villainz': at(10, 540, 430), 'Wavez': at(940, 450, 330), 'Platinumz': (24, 14, 374, 94), 'Glidez': (10, 6, 330, 62), 'GreasyDrumz': (12, 8, 350, 62),
    'Palettz': (24, 10, 344, 84), 'Spoolz': (44, 8, 364, 62), 'Strumz': at(180, 62, 330), 'StrumzSadboi': at(180, 66, 330), 'Voltz': (40, 8, 360, 62),
    'Voxbotz': (40, 8, 360, 62), 'Beaconz': (4, 2, 324, 64), 'HyperNova': (24, 8, 344, 62), 'Murmur': at(10, 55, 310), 'Keytarz': (70, 8, 480, 62),
    'TribalDrumz': (4, 8, 450, 60), 'TribalGroovez': (4, 8, 450, 60), 'TribalSamplez': (4, 8, 450, 60), 'Tribalz': (4, 8, 450, 60),
    'Machinez': (2, (50, 8, 410, 62)), 'Serpentz': (4, 8, 324, 62), 'Gremlinz': (4, 8, 324, 62), 'Vowelz': (4, 8, 324, 62)}

PART = 'one %s of many: the panel sets the one picked, as the plug-in\'s own screen does'
DRUM = [('PATTERN', ['Pattern', 'Tempo', 'Scale', 'Pattern Bank', 'Bar', 'Row', 'Song Position', 'Song Page', 'Metronome', 'Start', 'Protect']),
        ('SETUP', ['MIDI*', 'Part ? Channel', 'Velocity', 'Knobs', 'First Pad', 'Keyboard Octave', 'Bend Range', 'Tune'])]

MORE = {
    'Beaconz': {'more': [('DECKS', ['? Source']), ('FILES', ['Bank'])], 'unplaced': PART % 'deck or lane'},
    'Bladez': {'more': [('PLAY', ['Ribbon'])]},
    'Charonz': {'more': [('PADS', ['Pad ?'])]},
    'ChipCore': {'unplaced': 'only shown on its own screen: a light or a line of text'},
    'Doppelz': {'more': [('GRAB', ['Stop All', 'Clear Grabs', 'Trigger A', 'Trigger B'])]},
    'Flutez': {'more': [('TOUCH', ['Touch Key', 'Touch Scale', 'Touch Octave'])]},
    'Formantz': {'unplaced': PART % 'part or operator'},
    'Gremlinz': {'more': [('OSC', ['Table', 'Sample']), ('FX TYPES', ['FX? Type', 'FX? Mode', 'FX Route']), ('ARP', ['Arp', 'Arp Mode', 'Arp Octaves', 'Arp Rate', 'Swing', 'Dice', 'Pedal']),
                          ('MATRIX', ['W *', 'Edit Slot', 'Slot Goes To']), ('STEP EDIT', ['Edit Steps Of', 'Edit Step', 'Step Amp', 'Step Slope']), ('FILES', ['Open List', 'File', 'Load File'])],
                 'unplaced': PART % 'step'},
    'Grit': {'more': [('FILES', ['Sample'])]},
    'HyperNova': {'more': [('PROGRAM', ['Bank']), ('ARP', ['Arp Pattern'])]},
    'Knotz': {'unplaced': PART % 'head'},
    'Machinez': {'more': [('DRUM', ['Selected Drum', 'Drum Env'])], 'unplaced': 'a drum\'s steps kept as one number: its step keys set them'},
    'Mammothz': {'unplaced': 'the notes of the chord held, kept by its own chord key'},
    'Morsez': {'unplaced': PART % 'step'},
    'Murmur': {'more': [('TOUCH', ['Touch Play', 'Ribbon', 'Ribbon To', 'Ribbon Depth', 'Ribbon Spring', 'Ribbon Strip', 'Pad Mode', 'Bow Release', 'Cloud Pad'])]},
    'Novaz': {'more': [('MORE', ['Stretch Hold'])]},
    'Operatorz': {'more': [('OPERATOR', ['Op Touch Depth'])], 'unplaced': PART % 'operator of one channel'},
    'PaintedScore': {'more': [('PICTURES', ['Photo', 'Load', 'Next Photo', 'Refresh', 'Drives'])]},
    'Patchz': {'more': [('PLAY', ['Ribbon', 'Clear Cords'])]},
    'Pinz': {'more': [('PLAY', ['Attack Button', 'Clear Pins'])]},
    'Polyz': {'more': [('OSC', ['Osc Model', 'Osc? *', 'Sync 2>1', 'FM 3>1']), ('DUO', ['Duo*']), ('DCO', ['DCO *', 'Quality'])]},
    'Quartz': {'unplaced': PART % 'operator of one layer'},
    'Randomizer': {'pages': [('RAND', ['Randomize', 'Mutate', 'Undo', 'Recall Idea', 'Idea #', 'Mutate Amt', 'Style', 'Patch Type', 'Tonic']), ('KEEP', ['Keep *', 'MIDI Kill']),
                             ('SONG', ['Scale', 'Play', 'Keys', 'Tempo', 'Free BPM', 'Time', 'Swing', 'Evolve', 'Jingle Bars', 'Humanize']), ('FX', ['Delay *', 'Rev *', 'Glue', 'Drive', 'Tilt', 'Width']),
                             ('MOD', ['Mod ? *', 'Drift Speed']), ('LAYER A', ['A *']), ('LAYER B', ['B *']), ('LAYER C', ['C *']), ('LAYER D', ['D *'])]},
    'Revolver': {'more': [('PROGRAM', ['Bank'])]},
    'SampleMayhemz': {'more': [('FILES', ['Bank Slot'])]},
    'Serpentz': {'unplaced': PART % 'step, trigger, route or macro row'},
    'Shardz': {'more': [('FILE', ['Bank'])], 'unplaced': PART % 'slice'},
    'Sorrowz': {'more': [('PLAY', ['Lower', 'Higher', 'Turn'])]},
    'Speckz': {'more': [('FX', ['Program Trim'])], 'unplaced': PART % 'lane'},
    'Stationz': {'unplaced': PART % 'layer'},
    'Strumz': {'unplaced': 'where a finger is on the strum plate'}, 'StrumzSadboi': {'unplaced': 'where a finger is on the strum plate'},
    'Terminalz': {'more': [('PERFORM', ['Performance', 'Edit Part'])]},
    'TribalDrumz': {'more': [('PART', ['Part', 'Delay Type', 'Ring Mod ?', 'Cross Mod', 'Accent Last Step'])] + DRUM, 'unplaced': PART % 'part'},
    'TribalGroovez': {'more': [('PART', ['Part', 'Effect Type', 'Part Effect', 'Roll Type', '? Accent Last Step'])] + DRUM, 'unplaced': PART % 'part'},
    'TribalSamplez': {'more': [('PART', ['Part', 'Effect Type', 'Roll Type', 'Accent Last Step'])] + DRUM, 'unplaced': PART % 'part'},
    'Tribalz': {'more': [('OSC', ['P? OSC1', 'P? OSC2', 'P? OSC Mod', 'P? Motion Seq', 'P? Effect']), ('PLAY', ['Transpose'])] + DRUM},
    'Villainz': {'more': [('OSC 3', ['Osc3 WT Steps']), ('EFFECT 1', ['FX1 P7']), ('PLAY', ['Matrix Slot'])], 'unplaced': PART % 'step'},
}

SPECS = {name: {**({'art': ART[name]} if name in ART else {}), **MORE.get(name, {})} for name in {*ART, *MORE}}
