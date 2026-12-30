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
c.setAuthor('youlsa / I-ON SIDE-B')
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
label(163, 42, 'M-VAVE FM-1    /    v1.0.3', 10, 'B', white)
c.saveState()
clip = c.beginPath()
clip.rect(409, h-49, w-409, 49)
c.clipPath(clip, stroke=0)
c.drawImage('assets/ion-side-b.png', 425, h-80, width=156, height=156*2/3)
c.restoreState()
label(502, 58, 'The other side of I-ON Communications.', 9, 'M', navy, True, 175)

def section(x,y,title):
    box(x,y,4,14,red)
    label(x+10,y+11.5,title,13.2,'C',navy,limit=255)

label(24,84,'Start your first song',19,'C',navy)
c.saveState()
for edge,mid,color in [(24,430,'#FFF2C4'),(571,436,red)]:
    wave=c.beginPath()
    wave.moveTo(edge,h-95)
    wave.lineTo(mid,h-95)
    for j in range(6):
        y=h-95-j*73/6
        dx=5 if j%2==0 else -5
        wave.curveTo(mid+dx,y-4,mid+dx,y-8,mid,y-73/6)
    wave.lineTo(edge,h-168)
    wave.close()
    c.setFillColor(HexColor(color))
    c.drawPath(wave,stroke=0,fill=1)
c.saveState()
c.setStrokeColor(HexColor('#B79A48'))
c.setLineWidth(0.7)
c.setLineCap(1)
c.setDash(2.6, 2.4)
outline=c.beginPath()
outline.moveTo(25,h-92)
outline.lineTo(430,h-92)
outline.curveTo(432,h-92,432,h-94,433,h-95)
for j in range(6):
    y=h-95-j*73/6
    dx=5 if j%2==0 else -5
    outline.curveTo(433+dx,y-4,433+dx,y-8,433,y-73/6)
outline.curveTo(434,h-170,432,h-171,430,h-171)
outline.lineTo(25,h-171)
outline.curveTo(22,h-171,21,h-170,21,h-167)
outline.lineTo(21,h-96)
outline.curveTo(21,h-93,22,h-92,25,h-92)
outline.close()
c.drawPath(outline,stroke=1,fill=0)
c.restoreState()
c.setStrokeColor(HexColor(white))
c.setFillColor(HexColor(navy))
c.setLineWidth(2)
c.circle(433,h-131.5,13,stroke=1,fill=1)
c.restoreState()
label(433,135.5,'or',13,'B',white,True)
for divider in (155,289):
    box(divider,105,0.8,53,'#DBC681')
box(297,120,48,21,gold)
for i,(title,control,tip) in enumerate([
        ('01   Choose genre','GLO + PRESETS','Hold GLO and turn.'),
        ('02   Pick a piece','PRESETS','Release GLO. Pick 01–10.'),
        ('03   Play one song','PLAY','Play along with the band.'),
        ('Smart DJ','SEL + PLAY','SMART picks band sounds.')]):
    x=(24,158,292,446)[i]
    fg=white if i==3 else navy
    label(x+9,112,title,12.2,'B',fg,limit=114)
    label(x+9,136,control,15.1,'C',fg,limit=114)
    label(x+9,155,tip,10.5,'M',fg,limit=114)
# One shared control strip for both playback paths.
box(24,177,547,18,mist)
for left,right,key,action in [
        (24,280,'Hold OCT− / OCT+ (0.6 s)','Previous / next song'),
        (280,419,'ARP','Jam screen'),
        (419,571,'FX','Effects')]:
    width=fonts.stringWidth(key,'B',10.8)+7+fonts.stringWidth(action,'M',10.8)
    x=(left+right-width)/2
    label(x,189.6,key,10.8,'B',blue)
    label(x+fonts.stringWidth(key,'B',10.8)+7,189.6,action,10.8,'M',ink)
for x in (280,419):
    box(x,181,0.8,10,'#A6BCC8')

label(24,220,'Record a Jam',17,'C',navy)
label(148,219,'2 slots · 1,400 notes each',11,'B',blue,limit=382)
for i,(title,line1,line2) in enumerate([
        ('1   ARP   /   REC','Use K1 for VOX, KEYS or BASS.','Tap REC and play the keys.'),
        ('2   PLAY   /   SAVE','Press PLAY to stop. Release the keys.','Tap SAVE. Look for SAVED M01.'),
        ('3   HOME   /   PLAY','Press HOME to check the note icon.','Press PLAY to hear your part.')]):
    x=24+184*i
    box(x,229,179,57,paper if i!=1 else mist)
    label(x+8,245,title,12,'C',navy,limit=163)
    label(x+8,262,line1,10.5,'M',ink,limit=163)
    label(x+8,277,line2,10.5,'M',ink,limit=163)
c.saveState()
c.translate(379, h-215)
c.scale(0.875, 0.875)
c.translate(0, 295.5-h)
for x, color, status in [(0, red, 'Unsaved JAM'), (102, '#126BB2', 'Saved JAM')]:
    c.setFillColor(HexColor(color))
    c.ellipse(x, h-302, x+6.6, h-297, stroke=0, fill=1)
    box(x+5, 289, 1.6, 10, color)
    flag = c.beginPath()
    flag.moveTo(x+5, h-289)
    flag.curveTo(x+7, h-289, x+12, h-291, x+11, h-296)
    flag.curveTo(x+10, h-293, x+7, h-293, x+5, h-292)
    flag.close()
    c.drawPath(flag, stroke=0, fill=1)
    label(x+17, 300, status, 12, 'B', color)
c.restoreState()

# Keyboard setup follows the three recording steps.
box(24,291,547,34,navy)
label(32,305,'External MIDI Keyboard JAM',11,'C',gold,limit=149)
label(32,318,'Push ARP for Jam screen',10,'B',white,limit=109)
label(190,305,'BLE MIDI   /   Power on BLE MIDI Keyboard. Wait for "BT ON" on screen. Play.',10.9,'B',white,limit=373)
label(190,318,'USB MIDI   /   Connect MIDI Keyboard with USB cable. Wait for "USB ON" on screen. Play.',10.6,'M',white,limit=373)

# Fit the navigation block between the recorder and the manager.
c.saveState()
c.translate(0,h-331)
c.scale(1,0.828)
c.translate(0,310-h)
box(24,310,547,0.9,'#A6BCC8')
label(24,329,'Navigate ROCK-1',16,'C',navy,limit=150)
label(184,328,'Turn SELECT for main pages. Hold SEL and turn SELECT for details.',11.8,'M',navy,limit=387)
box(24,338,547,40,'#100D09')
c.drawImage('docs/img/rock-bass-env.png',33,h-375,width=528,height=33)
section(24,383,'Sounds from HOME')
label(175,394,'SEL + ALGORITHM',10.5,'B',blue,limit=110)
section(307,383,'More pages')
def shortcuts(x,top,rows,col=85,pitch=18):
    for i,(key,dest) in enumerate(rows):
        y=top+pitch*i
        if i%2==0:
            box(x,y,264,pitch,mist)
        label(x+8,y+pitch/2+4,key,11.8,'B',blue,limit=col-11)
        label(x+col,y+pitch/2+4,dest,11.8,'M',ink,limit=258-col)

shortcuts(24,401,[
    ('Tap ENV','Keys   /   K3     Hold ENV for envelope'),
    ('LFO','VOX   /   K2     Hold LFO for Seeds'),
    ('LFO twice','Bass   /   K2     Hold LFO for Bass Line'),
    ('SEQ','Drums   /   K2 kit     SEL + dial for Kit'),
    ('HOME  /  FX','Chords  /  Effects (hold for details)'),
    ('GLO','Set List    /    Hold for Band Mix')],pitch=13.5)
shortcuts(307,401,[
    ('ARP','Jam screen'),
    ('Hold SEQ','16-step drum sequencer'),
    ('Hold EDIT','Progression    /    SEL + EDIT Chords'),
    ('Hold HOME','Settings / +2 Guitar, +3 Smart DJ'),
    ('SET LIST','K1 slot / K2 bank / K3 song / K4 live'),
    ('Hold SEL','K1 source / K2 sounds / K3 WAIT')],col=90,pitch=13.5)
box(24,485,547,16,gold)
label(32,497,'SEL + ARP',11.8,'B',navy)
label(142,497,'Toggle guitar neck   /   K1 Pattern   K2 Scale or tones   K3 Green cue   K4 Tempo   /   HOME exits',11.5,'M',navy,limit=423)

box(24,502,547,14,mist)
label(30,512,'GLO',10.5,'B',blue)
label(60,512,'Hold   /   F3–B3 mute   C4–F4 solo   G4 all on',10.5,'M',navy,limit=213)
label(312,512,'BASS',10.5,'B',blue)
label(342,512,'K3 Pattern   /   K4 Length',10.5,'M',navy,limit=222)

c.restoreState()
box(24,505,547,0.9,'#A6BCC8')
section(24,511,'Song Manager on FM-1')
section(307,511,'PC Song Manager')
c.linkURL('https://github.com/youlsaion/ROCK-1/blob/main/docs/PC-SONG-MANAGER.md',(305,h-518,560,h-497),relative=0)
for x,rows in [(24,[
    'Tap SAVE   /   First free slot in My Songs (M01–M18).',
    'SAVED M01   /   Tap SAVE again to update M01.',
    'Stop. Hold SAVE. Turn SELECT, tap SAVE to open.',
    'My Songs   /   SELECT a slot. PLAY to load, again to start.',
    'Save As   /   Choose M01–M18. SAVE copies with JAM.',
    'HOME + SAVE stars a piece. HOME + PRESETS lists stars.']),
    (307,[
    '+ New Song or Edit Song   /   Drag steps in Song order.',
    'Guitar Practice   /   Land on green as chords change.',
    'Tempo Trainer   /   Set start, goal and BPM step.',
    'Load Song   /   Download MIDI, WAV or stems ZIP.',
    'Share backing   /   Copy link. Offline, use Open link.',
    'Setlist   /   Arrange up to 16 slots. Send to FM-1.'])]:
    for i,line in enumerate(rows):
        y=529+i*15
        if (x==307 and i==3) or (x==24 and i==0):
            box(x,y,264,15,gold)
            label(x+5,y+12,line,11,'B',navy,limit=254)
            continue
        if i%2==0: box(x,y,264,15,mist)
        label(x+5,y+12,line,10.7,'B' if i==0 else 'M',navy if i==0 else ink,limit=254)

box(24,624,547,0.9,'#A6BCC8')

section(24,639,'Lead the band with a MIDI controller')
label(307,650,'Hold HOME. Choose MIDI IN and set Notes to FOOT.',11.5,'M',navy,limit=264)
for i,values in enumerate([('SWITCH','CC','TAP','HOLD 600 ms'),
        ('A','80','Play / Stop','Three-bar ending'),
        ('B','81','Fill','One-bar break'),
        ('C','82','Chorus','Verse'),
        ('D','83','Loop Solo','Extend current Solo once')]):
    y=662+i*15
    box(24,y,547,15,navy if not i else mist if i%2 else white)
    for j,v in enumerate(values):
        label([34,120,196,364][j],y+13,v,11,'B' if j<2 or not i else 'M',gold if not i else ink)
label(451,675,'127 down / 0 up',10,'M',white,limit=110)
box(24,737,547,15,mist)
label(34,748,'CC 110 / 111',10.7,'B',blue)
label(120,748,'Previous / next song',10.7,'M',ink)
label(364,748,'CC 102   /   Start a WAIT slot',10.7,'B',navy)
box(24,752,547,20,paper)
box(24,752,86,20,gold)
label(34,766,'CC 11',11.5,'B',navy)
label(120,766,'Expression pedal',11.5,'M',ink)
label(364,766,'Band dynamics 0–100',11.5,'B',navy)
label(24,782,'CC 112 Guide   ·   113 / 114 Next / prev shape   ·   115 Trio   ·   116 Trade (SEL + F5)   ·   117 A–B   ·   118 Section loop   ·   119 Trainer',10.4,'B',navy,limit=547)
box(24,787,547,1,'#8ACCF7')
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
label(307,821,'youlsa    •    I-ON SIDE-B    •    youlsa@i-on.net',10.5,'M',grey)
c.linkURL('https://github.com/youlsaion/ROCK-1/blob/main/docs/MANUAL.md',(305,h-831,570,h-789),relative=0)
c.save()
