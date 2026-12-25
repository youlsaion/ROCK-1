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
label(163, 42, 'M-VAVE FM-1    /    v0.9.6', 10, 'B', white)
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
        ('03   Play one song','PLAY','Count in, then play along.'),
        ('Smart DJ','SEL + PLAY','Look for the DJ badge.')]):
    x=(24,158,292,446)[i]
    fg=white if i==3 else navy
    label(x+9,112,title,12.2,'B',fg,limit=114)
    label(x+9,136,control,15.1,'C',fg,limit=114)
    label(x+9,155,tip,10.5,'M',fg,limit=114)
# One shared control strip for both playback paths.
box(24,177,547,18,mist)
box(24,177,78,18,navy)
label(63,189.6,'BOTH MODES',10,'C',white,True,70)
for left,right,key,action in [
        (102,332,'Hold OCT− / OCT+ (0.6 s)','Previous / next song'),
        (332,445,'ARP','Jam on the keys'),
        (445,571,'FX','Tap keys for effects')]:
    width=fonts.stringWidth(key,'B',10.8)+7+fonts.stringWidth(action,'M',10.8)
    x=(left+right-width)/2
    label(x,189.6,key,10.8,'B',blue)
    label(x+fonts.stringWidth(key,'B',10.8)+7,189.6,action,10.8,'M',ink)
for x in (332,445):
    box(x,181,0.8,10,'#A6BCC8')

# Show the actual indicator strip from the middle (Vocal) screen.
label(24,229,'Find a page',19,'C',navy)
label(24,251,'Turn SELECT left or right to move between pages.',13,'B',blue)
box(24,262,547,52,'#100D09')
c.saveState()
clip=c.beginPath()
clip.rect(33,h-305,528,33)
c.clipPath(clip,stroke=0)
scale=528/240
c.drawImage('docs/img/rock-tabs.png',33-240*scale,h-272-(240-183)*scale,
            width=720*scale,height=240*scale)
c.restoreState()
label(24,332,'The highlight shows the group. The underline marks the page.',11.8,'M',grey)
section(24,353,'Page shortcuts')
section(307,353,'More pages')
def shortcuts(x,top,rows,col=85,pitch=22):
    for i,(key,dest) in enumerate(rows):
        y=top+pitch*i
        if i%2==0:
            box(x,y,264,pitch,mist)
        label(x+8,y+pitch/2+4,key,11.8,'B',blue,limit=col-11)
        label(x+col,y+pitch/2+4,dest,11.8,'M',ink,limit=258-col)

shortcuts(24,375,[
    ('HOME','Main screen'),
    ('ENV','Keyboard pages'),
    ('LFO','Vocal (VOX)'),
    ('SEQ','Drums'),
    ('FX','Effects menu'),
    ('GLO','Global pages')])
shortcuts(307,375,[
    ('ARP','Jam on the keys'),
    ('Jam K1','VOX (default), KEYS, BASS'),
    ('Hold SEQ','16-step drum sequencer'),
    ('Hold EDIT','Edit chord progression'),
    ('Hold HOME','Settings')],col=90,pitch=26.4)

section(24,531,'Mark and find favorites')
section(307,531,'Save and recall your edits')
shortcuts(24,553,[('HOME + SAVE','Add or remove a star'),
                  ('HOME + PRESETS','Browse favorites')],col=110)
label(24,613,'A star bookmarks the piece. Save edits separately.',11,'M',grey)
label(307,568,'Tap SAVE on any page to update the current slot.',11.5,'B',navy,limit=264)
label(307,590,'Stop, then hold SAVE for 0.6 s to open MY SONGS.',11.3,'M',ink,limit=264)
label(307,613,'SELECT slot   /   SAVE copy   /   PLAY load   /   EDIT reload',10.7,'B',navy,limit=264)

section(24,639,'Use a MIDI foot controller')
label(258,650,'Hold HOME. Choose MIDI IN and set Notes to FOOT.',11.5,'M',navy,limit=313)
for i,values in enumerate([('SWITCH','CC','TAP','HOLD 600 ms'),
        ('A','80','Play / Stop','Three-bar ending'),
        ('B','81','Fill','One-bar break'),
        ('C','82','Chorus','Verse'),
        ('D','83','Loop Solo','Repeat Song solo once')]):
    y=662+i*18
    box(24,y,547,18,navy if not i else mist if i%2 else white)
    for j,v in enumerate(values):
        label([34,120,196,364][j],y+13,v,11,'B' if j<2 or not i else 'M',gold if not i else ink)
label(451,675,'127 down / 0 up',10,'M',white,limit=110)
box(24,752,547,20,paper)
box(24,752,86,20,gold)
label(34,766,'CC 11',11.5,'B',navy)
label(120,766,'Expression pedal',11.5,'M',ink)
label(364,766,'Band dynamics 0–100',11.5,'B',navy)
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
