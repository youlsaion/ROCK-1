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
w, h = A4[0], A4[0] ** 2 / A4[1]
rl_config.useA85 = False
c = Canvas(str(out), pagesize=A4[::-1], invariant=True)
c.scale(A4[1] / w, A4[1] / w)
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
label(163, 42, 'M-VAVE FM-1    /    v1.0.5', 10, 'B', white)
c.saveState()
clip = c.beginPath()
clip.rect(409, h-49, w-409, 49)
c.clipPath(clip, stroke=0)
c.drawImage('assets/ion-side-b.png', 425, h-80, width=156, height=156*2/3)
c.restoreState()
label(502, 58, 'The other side of I-ON Communications.', 9, 'M', navy, True, 175)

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
# Keep the two playback paths above the shared controls.
box(24,181,547,44,mist)
for x in (214,365):
    box(x,189,0.8,28,'#A6BCC8')
for x,key,action in [
        (119,'Hold OCT− / OCT+','Previous / next song'),
        (290,'SEL + ARP','K2  ·  Notes or degrees'),
        (468,'Hold SEL + turn K1','HOME  ·  Humanize starts at 25–35')]:
    label(x,199,key,13,'B',blue,True,180)
    label(x,215,action,11,'M',navy,True,192)

label(24,241,'Keep a DJ take',12,'B',red)
label(112,241,'Stop  /  Hold SAVE  /  Recently Played  /  SAVE  /  Turn SELECT  /  SAVE',11,'M',ink,limit=452)
label(24,262,'Jam!!',18,'C',navy)
label(305,261,'2 slots  ·  Up to 2,200 notes each',11,'B',blue,limit=260)
for x,key,tip,color in [
        (24,'ARP','Press ARP and play the keys.',navy),
        (305,'REC','Tap REC to record your part.',red)]:
    box(x,269,46,24,color)
    label(x+23,285,key,13,'C',white,True)
    label(x+55,285,tip,13,'M',ink,limit=211)

box(24,313,547,0.8,'#A6BCC8')
box(24,323,70,24,navy)
label(59,339,'SELECT',13,'C',white,True)
label(103,339,'Turn for Keys, Bass, VOX, Drums and more.',14,'M',ink,limit=260)
box(371,323,58,24,navy)
label(400,339,'HOME',13,'C',white,True)
label(438,339,'Hold for settings.',14,'M',ink,limit=133)
box(24,357,547,1,'#8ACCF7')
link='https://youlsaion.github.io/ROCK-1/emu/'
qr=QrCodeWidget(link,barBorder=2)
size=qr.getBounds()[2]
d=Drawing(44,44,transform=[44/size,0,0,44/size,0,0])
d.add(qr)
renderPDF.draw(d,c,23,h-410)
label(77,384,'WEB EMULATOR',11,'C',navy)
label(77,400,'Scan or click, then choose Switch on.',10.5,'M',blue)
c.linkURL(link,(22,h-412,266,h-367),relative=1)
label(307,384,'FULL MANUAL  /  GITHUB',11,'C',red)
label(307,400,'youlsa    •    I-ON SIDE-B    •    youlsa@i-on.net',10.5,'M',grey)
c.linkURL('https://github.com/youlsaion/ROCK-1/blob/main/docs/MANUAL.md',(305,h-410,570,h-368),relative=1)
c.save()
