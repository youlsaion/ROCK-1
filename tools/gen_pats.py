#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""ROCK-1 factory bank. Hex digits are step positions 0..f, one bar per mask."""
from pathlib import Path

# label bpm mode swing drive room kit | kick snare closed open tom | bass intervals | chord degrees bars | three keyboard slots, gate (steps), keys
# Keys are 16 hexadecimal masks ordered low to high (1, 2, 4, 8).
# A zero lets previous notes ring out. F plays all four, 9 the outer pair.
SCORES = """
CLASSIC 116 4  8 42 26 0  068a     4c   02468ace e  -  02468ace 0075 1741 1   12  1  8  4 f00000c0f000c000
BLUES    94 4 58 35 28 1  08b      4c   0369cf   f  -  038b     0579 1454 2    2  6 14  3 300ce003c00ef0c0
HARD    128 5  0 68 20 2  0268a    4c   02468ace 6e -  0268ace  0070 1764 1   13  5 12  3 f0000050f0c0e000
PUNK    178 0  0 57 10 3  028a     4c   02468ace a  -  02468ace 0007 1454 1    1 17  9  1 9000909090009090
GRUNGE  102 5  9 64 27 4  0378a    4c   02468ace 2e -  0378ac   0057 1364 2    8 22  9  5 50000008a0005000
INDIE   124 0  5 22 36 5  069      4c   02468ace 6  d  0469ce   0709 1564 1    7  2 19  4 1040802010804020
ALT     110 1  3 44 30 6  0368b    4c   02468ace b  -  0368be   0750 1473 1    9  6  5  3 300c00a0300c0060
GARAGE  148 4  7 60 15 7  068      4c   02468ace 2a -  0268ac   0075 1415 1   17  3 13  2 f000e0c0f000e0c0
SURF    154 5  0 23 61 8  08a      4c   02468ace e  37 02468ace 0757 1465 1   15 17  2  2 50a000c050a000c0
PSYROCK 104 1 22 41 58 9  038      4c   02468ace 6  bf 0368b    0750 1417 2   19 18 16  6 3000400800402000
PROG    132 1  0 46 32 10 0368be   4c   0368be   e  a  0368be   0752 1745 1   18 12 21  4 1002004080040020
FUNKROK 108 1 26 31 16 11 0369b    4c   0123456789abcdef 6e - 03679be 0705 1417 1   11  8 15  1 200c02a0040e020c
SOUTH   112 4 35 39 23 12 038b     4c   0368bcef e  -  03478bcf 0579 1741 2   14  3  2  4 f00000c0700ef000
FOLK     98 0 14 12 33 13 08       4c   02468ace -  -  048c     0707 1645 1    4  0 10  6 1040208010408020
POST     86 3  0 21 68 14 06a      8    048c     c  ef 08a      0720 1452 2    0 18 10  8 1000408020004080
SHOEGAZ 120 3  0 54 72 15 068b     4c   02468ace 26ae - 02468ace 0007 1424 2   23 18  7 16 f000000000000000
GLAM    122 4  4 49 29 16 028      4c   048c     a  6e 02468ac  0705 1745 1    3  1 21  3 3000f0c030f0f000
POPPUNK 166 0  0 51 18 17 0268ae   4c   02468ace 6e -  02468ace 0000 1564 1    5  1  8  2 f00090c0f0c0e090
METAL   150 5  0 75 18 18 02368ab  4c   02468ace e  -  0234678abcef 0007 1671 1   21 13 20  3 9005009090059000
THRASH  182 2  0 80 10 19 013589bd 26ae 048c     c  -  0123456789abcdef 0001 1217 1    1 13  5  1 9090090090900909
DOOM     76 2  0 77 44 20 06       8    048c     c  e  068      0105 1261 2   20 22 16  9 70000000e0000000
STONER   92 5 29 71 32 21 0378b    4c   02468ace 6e f  0378be   0357 1743 2   22 13 16  6 50000080a0005000
"""


# Genre and slot order are stable storage IDs. Titles fit the 240 px display.
TITLES = """
CLASSIC Backroad King|Chrome Horses|Whiskey Mile|Southbound|Lucky Fender|Last Encore|Highway Rust|Roadhouse 9|Burning Tires|Radio Rebel
BLUES Tin Roof Blues|Busted Slide|River Mud|Cheap Bourbon|Boxcar Joe|Bent Strings|Twelve Bars|Porch Light|Hard Luck|Delta Train
HARD Amp Trouble|Iron Highway|Full Throttle|Stack Attack|Black Leather|Riff Machine|Loud Enough|Burn the Fuse|Crank It Up|Dirty Power
PUNK No Curfew|Busted Vans|Cheap Seats|Three Chords|Riot Squad|Rent Strike|No Apologies|Torn Flyers|Last Bus Out|Safety Pin
GRUNGE Mud Season|Flannel Coat|Damp Concrete|Rusty Nails|Drainpipe|Bad Wiring|Ashtray Sun|Basement Mold|Paper Walls|Broken Teeth
INDIE Borrowed Amp|Tape Hiss|Side Street|Faded Denim|Roommates|Bike Chain|June Motel|Pocket Radio|Slow Goodbye|Secondhand
ALT Static Bloom|Wrong Exit|Loose Screws|Bent Antenna|Stray Dogs|Dead Air|Exit Wound|Fault Line|Ghost Channel|Cut the Wire
GARAGE Oil Stain|One Take|Cheap Fuzz|Broken Jack|Hot Rod|Loose Lug|Bare Bulb|Bad Spark|Tin Can Amp|Wrecking Yard
SURF Riptide Run|Reef Rider|Longboard|Shark Alley|Point Breaker|Low Tide|Salt Spray|Beach Patrol|Jetty Jump|Tube Spring
PSYROCK Painted Sky|Third Mirror|Liquid Sun|Mushroom Hill|Kaleidoscope|Purple Room|Cosmic Bus|Daisy Chain|Spiral Garden|Backward Tape
PROG Odd Measure|Atlas Rising|Ivory Tower|Clockwork Sea|Glass Citadel|Seventh Door|Solar Archive|Lost Meridian|Tower of Five|Final Passage
FUNKROK Grease Trap|Pocket Knife|Slap Happy|Rubber Sole|Hot Mustard|Chicken Wire|Low Rider|Brass Knuckle|Dirty Wah|Thumbprint
SOUTH Dixie Steel|Georgia Rain|Gator Road|Red Clay|Bourbon Creek|Long Haul|Cotton Mill|Swamp Runner|Peachwood|County Line
FOLK Old Oak Tree|Dusty Boots|Six Strings|Rust Belt|Cedar Creek|Letters Home|Maple Leaves|Coal Town|Northbound|Harvest Road
POST Distant Fires|Empty Bridge|Quiet Giants|Snow on Rails|After the War|Floodplain|Silent Peaks|Broken Levee|First Light|Last Horizon
SHOEGAZ Pedalboard|Soft Focus|Blurred Lens|Haze Blanket|Fuzz Halo|Distant Bells|Washed Away|Soft Static|Feedback Sea|Violet Snow
GLAM Glitter Boots|Velvet Stage|Lipstick Riot|Mirror Stars|Platform King|Silver Mane|Cheap Thrills|Backstage|Strut It Out|Flashbulbs
POPPUNK Skate Park|Summer Crush|Fake ID|Detention|Bus Stop Kiss|Busted Deck|Late for Class|Parking Lot|Bad Hair Day|Senior Skip
METAL Steel Legion|War Hammer|Iron Oath|Blazing Blade|Forge Master|Dragon Teeth|Black Anvil|Chain Breaker|Army of Ash|Molten Crown
THRASH Speed Kills|Pit Charge|Razor Riff|Neck Snap|Toxic Spill|Chain Saw|Blast Zone|Shred Patrol|War Machine|Final Impact
DOOM Stone Coffin|Bell Tower|Grave Dust|Black Mass|Buried Sun|Low Funeral|Heavy Earth|Witch Trial|Last Sermon|Crimson Tomb
STONER Desert Rat|Cactus Fuzz|Low Octane|Sand Engine|Heavy Dunes|Van Smoke|Baked Asphalt|Rust Canyon|Big Muffler|Slow Burner
"""


def mask(steps):
    return sum(1 << int(x, 16) for x in set(steps) if x != "-")


def generate():
    lines = ["/* SPDX-License-Identifier: GPL-3.0-only */",
             "/* Generated by tools/gen_pats.py. Step zero is the low bit. */",
             "static const rock_t ROCK[EN_NGENRE] = {"]
    rows = [line.split() for line in SCORES.strip().splitlines()]
    assert len(rows) == len({row[0] for row in rows}) == 22
    assert [int(row[6]) for row in rows] == list(range(22))
    for name, bpm, mode, swing, drive, room, kit, kick, snare, hat, op, tom, bass, iv, chords, bars, k1, k2, k3, gate, keys in rows:
        assert len(name) <= 7 and len(iv) == len(chords) == 4
        assert len(keys) == 16 and keys[0] != "0" and 1 <= int(gate) <= 16
        assert all(0 <= int(t) < 24 for t in (k1, k2, k3))
        grid = [mask(s) for s in (kick, snare, hat, op, tom, bass)]
        notes = ", ".join(str(int(m, 16)) for m in keys)
        assert grid[0] & grid[5] & 1 and grid[1]
        lines.append(f'    {{"{name}", {bpm}, {mode}, {swing}, {drive}, {room}, {kit},')
        lines.append("     " + ", ".join(f"0x{x:04x}" for x in grid) + ",")
        lines.append("     {" + ", ".join(iv) + "}, {" + ", ".join(chords) +
                     f"}}, {bars}, {{{k1}, {k2}, {k3}}}, {gate}, {{{notes}}}}},")
    lines.extend(["};", ""])
    catalog = [line.split(" ", 1) for line in TITLES.strip().splitlines()]
    assert [g for g, _ in catalog] == [r[0] for r in rows]
    titles = [names.split("|") for _, names in catalog]
    assert all(len(bank) == 10 for bank in titles)
    assert len({name.upper() for bank in titles for name in bank}) == 220
    assert all(0 < len(name) <= 14 and name.replace(" ", "").isascii() and
               name.replace(" ", "").isalnum() for bank in titles for name in bank)
    lines.append("static const char *const ROCK_TITLES[EN_NGENRE][EN_NPIECES] = {")
    for bank in titles:
        lines.append("    {" + ", ".join(f'"{name}"' for name in bank) + "},")
    lines.extend(["};", ""])
    lines.append("/* Transition weights for pieces 09 and 10. */")
    edges = []
    for row in rows:
        a, b, c, d = (int(x) - 1 for x in row[14])
        assert a == 0 and all(0 <= x < 7 for x in (b, c, d))
        moves = ", ".join(f"{{{x}, {y}, 12}}" for x, y in ((a,b), (b,c), (c,d), (d,a)))
        edges.append(f"    {{2, 4, {d}, 1, {row[15]}, 0, {{{moves}}}}},")
    lines.append((" " + chr(92) + "\n").join(["#define ROCK_CHORD_ROWS", *edges]))
    return "\n".join(lines + [""])


if __name__ == "__main__":
    target = Path(__file__).resolve().parents[1] / "firmware/src/dsp/pats.h"
    target.write_text(generate(), encoding="utf8", newline="\n")
