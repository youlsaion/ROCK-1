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


navy = '#071D3A'
blue = '#195573'
mist = '#EDF4F7'
white = '#FFFFFF'
gold = '#FFDA55'
# Keep the masthead free of operating instructions.
box(0, 0, 409, 58, navy)
label(24, 39, 'ROCK-1', 30, 'C', white)
label(163, 25, 'LIVE CHEAT SHEET', 13, 'C', gold)
label(163, 42, 'M-VAVE FM-1    /    v0.9.5', 10, 'B', white)
c.saveState()
clip = c.beginPath()
clip.rect(409, h-43, w-409, 43)
c.clipPath(clip, stroke=0)
c.drawImage('assets/ion-side-b.png', 420, h-76, width=166, height=166*2/3)
c.restoreState()
label(502, 52, 'The other side of I-ON Communications.', 9, 'M', navy, True, 175)

def section(x,y,title):
    box(x,y,4,14,red)
    label(x+10,y+11.5,title,13.2,'C',navy,limit=255)

def steps(x, y, items, col=94, pitch=16):
    for i,(key,action) in enumerate(items):
        top=y+i*pitch
        if not i%2:
            box(x,top,264,pitch,mist)
        label(x+5,top+pitch*.5+3.5,key,10.4,'B',blue,limit=col-7)
        label(x+col,top+pitch*.5+3.5,action,10.5,limit=261-col)

label(24,84,'Start your first song',19,'C',navy)
label(277,83,'On HOME, select BPM and close FX. Try PSYROCK 01 first.',11,'M',grey,limit=294)
for i,(title,control,tip) in enumerate([
        ('Choose a genre','GLO + PRESETS','Hold GLO and turn PRESETS.'),
        ('Pick a piece','PRESETS','Release GLO. Turn to pick 01–10.'),
        ('Start the band','Press PLAY','Count four beats, then join in.')]):
    x=24+185*i
    box(x,95,177,73,gold if i==2 else mist)
    label(x+10,112,'0'+str(i+1),11,'C',navy if i==2 else red)
    label(x+34,112,title,11.8,'B',navy)
    label(x+10,136,control,17,'C',navy,limit=160)
    label(x+10,155,tip,10.7,'M',navy,limit=160)
label(24,184,'Follow the highlighted chord.',11.3,'B',navy)
label(168,184,'03/08 means bar 3 of 8.  > shows the next section.',10.8,'M',ink,limit=246)
label(426,184,'Press PLAY again to stop.',11.2,'B',red)

section(24,200,'Adjust the band on HOME')
section(307,200,'Control the vocal')
steps(24,221,[
    ('K1 / K2','Tempo / key in semitones'),
    ('K3 / SEL + K3','Band dynamics / motion'),
    ('K4 SONG','Full, Repeat, Verse, Chorus, Solo'),
    ('SEL + K1','Humanize timing and touch (0–100)'),
    ('SEL + OCT− / OCT+','Shift down / up one semitone'),
    ('SEL + A4','Return to the original key'),
    ('SEL + HOME','Switch chord names / degrees'),
    ('SEL + PRESETS','Queue a piece for the next bar')])
box(307,221,264,32,paper)
label(314,234,'Hold SEL alone for 0.8 s, then release.',11.5,'B',red)
label(314,247,'Repeat to restore the voice. Listen for it in Verse.',10.4,'M',ink)
label(307,267,'Turn SELECT past Bass line for Vocal, then Seeds.',11,'B',navy,limit=264)
steps(307,273,[
    ('Vocal K1 / K2','OFF, KEEP or RAND / voice (auto-save)'),
    ('Vocal K3 / K4','Level / ON, MUTE or SOLO'),
    ('SEL + K1 / K3','On Vocal, new seed / variation'),
    ('Seeds K1 / K2','Pick a track / set its variation'),
    ('Seeds K3 / K4','Lock / seed number (0 for new)')],col=85,pitch=15.2)

section(24,361,'Mark and find favorites')
section(307,361,'Save and recall your edits')
steps(24,382,[('HOME + SAVE','Add or remove the gold star'),
              ('HOME + PRESETS','Browse favorites across genres')])
label(24,427,'A star bookmarks the piece. Save edits separately.',10.5,'M',grey)
label(307,394,'Tap SAVE on any page to update the current slot.',10.7,'B',navy,limit=264)
label(307,410,'Stop, then hold SAVE for 0.6 s to open MY SONGS.',10.6,'M',ink,limit=264)
label(307,427,'SELECT slot   /   SAVE copy   /   PLAY load   /   EDIT reload',10.5,'B',navy,limit=264)

section(24,444,'Follow the arrangement')
label(280,455,'FULL repeats with a count-in. REPEAT skips the next count.',10.7,'B',grey,limit=292)
for i,(s,bars) in enumerate(zip('Intro Verse Pre Chorus Verse Pre Chorus Solo Bridge Fill Chorus Outro'.split(),[4,8,4,8,8,4,8,16,8,1,8,3])):
    x=24+i*45.6
    box(x,465,44.5,32,gold if i==7 else red if i in (3,6,10) else navy)
    color=navy if i==7 else white
    label(x+22,478,s,11,'B',color,True)
    label(x+22,490,f'{bars} bar'+('s' if bars!=1 else ''),9.5,'M',color,True)
label(24,511,'BLUES   Intro 4  /  Verse 12  /  Chorus 12  /  Verse 12  /  Chorus 12  /  Solo 12  /  Fill 1  /  Chorus 12  /  Outro 3',10,'B',grey)

section(24,526,'Cue a section on HOME')
label(287,537,'Hold SEL and tap a white key. Keys 1–6 exit Song Mode.',10.7,'B',navy,limit=284)
keys='Intro Verse Pre Chorus Bridge Fill Song Count Solo Reset Break Stop Feel Drums Trade Meter'.split()
for i,(note,action) in enumerate(zip('F3 G3 A3 B3 C4 D4 E4 F4 G4 A4 B4 C5 D5 E5 F5 G5'.split(),keys)):
    x=24+i*34.2
    box(x,547,33,46,[mist,gold,paper][0 if i<6 else 1 if i<10 else 2])
    box(x,592,33,2,navy)
    label(x+16.5,558,str(i+1).zfill(2),8,'C',grey,True)
    label(x+16.5,572,note,11.8,'C',navy,True)
    label(x+16.5,586,action,10,'B',ink,True,32)
label(24,609,'Keys 1–6',10.8,'B',red)
label(74,609,'Tap for the next bar or hold for a temporary change. SEL + E4 toggles Song Mode.',10.8)

section(24,625,'Practice with SEL held')
steps(24,646,[('F4 / G4','Set count-in / loop the solo'),
    ('B4 / C5','One-bar break / stop time'),
    ('D5','Normal, half or double time'),
    ('E5 / F5','Drum solo / trade fours with keys'),
    ('G5','Change meter while stopped'),
    ('PLAY','Start Smart DJ')],col=68,pitch=16)
section(307,625,'Use a MIDI foot controller')
label(307,657,'Hold HOME. Choose MIDI IN and set Notes to FOOT.',10.6,'B',navy)
for i,values in enumerate([('CC','TAP','HOLD 600 ms'),('A   80','Play / Stop','Three-bar ending'),
    ('B   81','Fill','One-bar break'),('C   82','Chorus','Verse'),('D   83','Loop Solo','Repeat Song solo once')]):
    y=662+i*15.6
    box(307,y,264,15.6,navy if not i else mist if i%2 else white)
    for j,v in enumerate(values):
        label([313,364,429][j],y+11.3,v,10.4,'B' if not j or not i else 'M',gold if not i else ink,limit=[48,62,141][j])
label(24,758,'ENV / LFO / SEQ   Keys / Bass / Drums     •     ARP   Jam',10.1,'B',blue,limit=264)
label(307,758,'Switches 127 down / 0 up     •     CC 11   Band dynamics',10.1,'B',blue,limit=264)
label(24,773,'SEL + ALGORITHM   Sound or kit     •     Hold SEQ   Steps',10.1,'B',blue,limit=264)
label(307,773,'Hold EDIT   Chord chart     •     REC   Hold / release chord',10.1,'B',blue,limit=264)
box(24,784,547,1,'#8ACCF7')
link='https://youlsaion.github.io/ROCK-1/emu/'
qr=QrCodeWidget(link,barBorder=2)
size=qr.getBounds()[2]
d=Drawing(44,44,transform=[44/size,0,0,44/size,0,0])
d.add(qr)
renderPDF.draw(d,c,23,h-831)
label(77,805,'WEB EMULATOR',11,'C',navy)
label(77,821,'Scan or click, then choose Switch on.',10.5,'M',blue)
c.linkURL(link,(22,h-833,266,h-788),relative=0)
label(307,805,'FULL MANUAL  /  GITHUB',11,'C',red)
label(307,821,'Nate Park    •    I-ON SIDE-B    •    youlsa@i-on.net',10.5,'M',grey)
c.linkURL('https://github.com/youlsaion/ROCK-1/blob/main/docs/MANUAL.md',(305,h-831,570,h-789),relative=0)
c.save()
