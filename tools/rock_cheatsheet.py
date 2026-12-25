# SPDX-License-Identifier: GPL-3.0-only
"""Create the one-page live reference. Run from the repository root with ReportLab."""
from pathlib import Path
from reportlab.lib.pagesizes import A4
from reportlab import rl_config
from reportlab.lib.colors import HexColor
from reportlab.pdfbase import pdfmetrics as fonts
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen.canvas import Canvas
from reportlab.graphics.barcode.qr import QrCodeWidget
from reportlab.graphics.shapes import Drawing
from reportlab.graphics import renderPDF

out = Path("output/pdf/ROCK-1-Cheatsheet.pdf")
out.parent.mkdir(exist_ok=True, parents=True)
for key, name in [('B','BarlowSemiCondensed-Bold'), ('M','BarlowSemiCondensed-Medium'),
                  ('C','ChakraPetch-Bold')]:
    fonts.registerFont(TTFont(key, f'assets/fonts/{name}.ttf'))
w, h = A4
rl_config.useA85 = False
c = Canvas(str(out), pagesize=A4, invariant=True)
c.setTitle('ROCK-1 | Live cheat sheet for M-VAVE FM-1')
c.setAuthor('Nate Park / I-ON SIDE-B')
ink, red, gold, paper, grey = '#211C20', '#B9263B', '#FFD447', '#FFF7E3', '#524A4D'


def box(x, y, width, height, color):
    c.setFillColor(HexColor(color))
    c.rect(x, h-y-height, width, height, stroke=0, fill=1)


def label(x, y, s, size=11, style='M', color=ink, center=False, limit=None):
    tw = fonts.stringWidth(s, style, size)
    if limit and tw > limit:
        raise ValueError((s, tw, limit))
    c.setFillColor(HexColor(color))
    c.setFont(style, size)
    c.drawString(x-tw/2 if center else x, h-y, s)


def heading(x, y, title, width=264):
    box(x, y, 4, 15, red)
    label(x+10, y+12, title, 14, 'C', limit=width-10)


def rows(x, y, entries, col=99):
    for i, (key, action) in enumerate(entries):
        top = y+i*15.8
        if i % 2 == 0:
            box(x, top, 264, 15.8, '#F3F1ED')
        label(x+5, top+12.6, key, 10.6, 'B', limit=col-6)
        label(x+col, top+12.6, action, 10.6, limit=260-col)


navy = '#04173B'
ice = '#8ACCF7'
box(0, 0, w, 76, navy)
box(0, 76, w, 4, ice)
# Letterbox the unmodified 3:2 logo inside a white header panel.
box(0, 0, 188, 76, '#FFFFFF')
c.saveState()
clip = c.beginPath()
clip.rect(0, h-55, 188, 55)
c.clipPath(clip, stroke=0)
c.drawImage('assets/ion-side-b.png', -17, h-102, width=222, height=148)
c.restoreState()
label(94, 67, 'The other side of I-ON Communications.', 9.8, 'M', navy, True, 180)
label(203, 44, 'ROCK-1', 34, 'C', '#FFFFFF')
label(203, 61, 'M-VAVE FM-1    /    LIVE CHEAT SHEET', 9, 'B', ice)
label(372, 23, 'START PLAYING', 11, 'C', ice)
label(372, 41, 'Choose a genre and piece. Press PLAY.', 11, 'B', '#FFFFFF', limit=214)
label(372, 58, 'Hold SEL alone 0.8 s. Release to toggle VOX.', 10.5, 'M', '#FFFFFF', limit=214)
heading(24, 96, 'WHITE KEYS   /   HOLD SEL', 400)
label(346, 108, 'On HOME, select BPM and close FX.', 11, 'B', grey)
keys = ['Intro','Verse','Pre','Chorus','Bridge','Fill','Song','Count','Solo','Reset','Break','Stop','Feel','Drums','Trade','Meter']
for i, (note, action) in enumerate(zip('F3 G3 A3 B3 C4 D4 E4 F4 G4 A4 B4 C5 D5 E5 F5 G5'.split(), keys)):
    x = 24+i*34.2
    box(x, 122, 33, 56, [paper, gold, '#FAE3E4'][0 if i<6 else 1 if i<10 else 2])
    box(x, 176, 33, 2, ink)
    label(x+16.5, 135, str(i+1).zfill(2), 8, 'C', grey, True)
    label(x+16.5, 151, note, 12, 'C', ink, True)
    label(x+16.5, 169, action, 10, 'B', ink, True, 32)
label(24, 195, 'Keys 1–6', 11, 'B', red)
label(75, 195, 'Tap to cue the next bar. Hold for a temporary change. A manual cue leaves Song Mode.', 11)
heading(24, 213, 'SONG MODE   /   SEL + E4', 400)
label(390, 225, '80 bars   •   PLAY to stop', 11, 'B', grey)
for i,(s,bars) in enumerate(zip('Intro Verse Pre Chorus Verse Pre Chorus Solo Bridge Fill Chorus Outro'.split(),[4,8,4,8,8,4,8,16,8,1,8,3])):
    x = 24+i*45.6
    box(x, 236, 44.5, 34, gold if i==7 else red if i in (3,6,10) else ink)
    color = ink if i==7 else paper
    label(x+22, 249, s, 11, 'B', color, True)
    label(x+22, 263, f'{bars} bar'+('s' if bars!=1 else ''), 9.5, 'M', color, True)
label(24, 282, 'BLUES   Intro 4  /  Verse 12  /  Chorus 12  /  Verse 12  /  Chorus 12  /  Solo 12  /  Fill 1  /  Chorus 12  /  Outro 3', 10, 'B', grey)
heading(24, 288, 'PLAY & TRANSPOSE')
heading(307, 288, 'LIVE CUES   /   HOLD SEL')
rows(24, 311, [
    ('PLAY', 'Start, stop or cancel the count'),
    ('GLO + PRESETS', 'Change genre'),
    ('PRESETS', 'Choose piece 01–10'),
    ('SEL + PRESETS', 'Queue a piece for the next bar'),
    ('HOME + SAVE', 'Add or remove favorite (star)'),
    ('HOME + PRESETS', 'Browse favorites across genres'),
    ('K1 / K2', 'Tempo / Key in semitones'),
    ('K3', 'Band dynamics'),
    ('SEL + OCT− / OCT+', 'Down / up one semitone'),
    ('SEL + A4', 'Undo transpose steps'),
    ('SEL + HOME', 'Chord names / scale degrees'),
    ('K4 SONG', 'Full, Repeat, Verse, Chorus, Solo')])
rows(307, 311, [
    ('E4   Song', 'Toggle Song Mode (default on)'),
    ('F4   Count', 'Off, 1, 2 or 4 bars'),
    ('G4   Solo', 'Loop Solo (BLUES 12, others 16)'),
    ('B4   Break', 'Rest for one bar'),
    ('C5   Stop time', 'Hit beat one, then rest'),
    ('D5   Feel', 'Normal, half or double time'),
    ('E5   Drums', 'Four bars of drums'),
    ('F5   Trade', 'Trade fours with Keyboard'),
    ('G5   Meter', 'Cycle meters while stopped'),
    ('PLAY', 'Start Smart DJ'),
    ('K1 on HOME', 'Humanize 0–100'),
    ('K3 on HOME', 'Motion')])
heading(24, 511, 'VOX & SOUNDS')
rows(24, 531, [('SELECT', 'Past Bass line for Vocal, then Seeds'),
               ('Vocal K1', 'OFF / KEEP / RAND'),
               ('Vocal K2', 'Voice (saved automatically)'),
               ('Vocal K3 / K4', 'Level / ON, MUTE or SOLO'),
               ('Vocal SEL + K1', 'New vocal seed'),
               ('Vocal SEL + K3', 'Vocal variation'),
               ('Seeds K1 / K2', 'Select track / Variation'),
               ('Seeds K3 / K4', 'Lock / Seed (0 for new)'),
               ('ENV / LFO / SEQ', 'Keyboard / Bass / Drums'),
               ('SEL + ALGORITHM', 'Select a sound or drum kit')], col=93)
heading(307, 511, 'MIDI FOOT CONTROL')
label(307, 546, 'Hold HOME. Select MIDI IN and set Notes to FOOT.', 11, 'B')
label(307, 562, 'Momentary switches send 127 down and 0 up.', 10.8)
for i,values in enumerate([('CC','TAP','HOLD 600 ms'),('A   80','Play / Stop','Three-bar ending'),
                           ('B   81','Fill','One-bar break'),('C   82','Chorus','Verse'),
                           ('D   83','Loop Solo','Repeat Song solo once')]):
    y = 571+i*18
    box(307, y, 264, 18, ink if not i else '#F3F1ED' if i%2 else '#FFFFFF')
    for j, v in enumerate(values):
        label([313,364,429][j], y+12.5, v, 10.6, 'B' if not j or not i else 'M',
              gold if not i else ink, limit=[48,62,141][j])
label(307, 681, 'CC 11   Expression pedal controls Band Dynamics.', 10.8, 'B')
for i, tab in enumerate('BPM KEYS BASS VOX DRM FX MIX GLO'.split()):
    x = 24 + i*42
    box(x, 694, 41, 16, gold if tab == 'VOX' else ink)
    label(x+20.5, 705.5, tab, 10, 'B', ink if tab == 'VOX' else paper, True)
label(367, 705.5, 'ARP opens Jam   /   Hold SEQ for steps', 10.5, 'B', red, limit=204)
box(24, 715, 547, 40, paper)
box(24, 715, 4, 40, red)
label(35, 730, 'SAVE A PIECE', 12, 'C', red)
label(130, 730, 'Press GLO, check the slot on Global, then tap SAVE. Elsewhere SAVE cues a breakdown.', 10.8, 'B', limit=435)
label(35, 746, 'On Global, holding SEL + SAVE for 1.5 seconds restores the factory slot and erases your saved version.', 11)
link = 'https://youlsaion.github.io/ROCK-1/emu/'
qr = QrCodeWidget(link, barBorder=2)
size = qr.getBounds()[2]
d = Drawing(56,56,transform=[56/size,0,0,56/size,0,0])
d.add(qr)
renderPDF.draw(d,c,22,h-816)
label(85, 775, 'PLAY IN YOUR BROWSER', 12, 'C')
label(85, 793, 'Scan or click to launch ROCK-1, then click Switch on.', 10.5)
label(85, 809, 'youlsaion.github.io/ROCK-1/emu/', 10.5, 'B', red)
c.linkURL(link,(22,h-819,303,h-758),relative=0)
label(358, 775, 'FULL MANUAL  /  GITHUB', 12, 'C', red)
label(358, 793, 'Nate Park   /   I-ON SIDE-B', 11, 'B')
label(358, 809, 'ROCK-1 v0.9.4    •    youlsa@i-on.net', 10.5, 'M', grey)
c.linkURL('https://github.com/youlsaion/ROCK-1/blob/main/docs/MANUAL.md',
          (358,h-782,552,h-758),relative=0)
c.save()
