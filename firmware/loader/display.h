/* SPDX-License-Identifier: GPL-3.0-only
 * Standalone RAM-only loader display. No app references, allocation or IRQs.
 * Finish every SPI DMA before reusing the row or returning to flash I/O. */
#include "fm1_lcd_hw.h"
#include "../src/stage_art.h"
#ifndef EN_VERSION
#define EN_VERSION "DEV"
#endif

/* 5x7 columns, low bit at the top. */
static const char letters[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-.%";
static const uint8_t shapes[][5]={
    {62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},{24,20,18,127,16},
    {39,69,69,69,57},{60,74,73,73,48},{1,113,9,5,3},{54,73,73,73,54},{6,73,73,41,30},
    {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
    {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
    {0,65,127,65,0},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
    {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
    {62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
    {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
    {3,4,120,4,3},{97,81,73,69,67},{8,8,8,8,8},{0,96,96,0,0},{67,35,16,104,100}
};
_Static_assert(sizeof shapes == (sizeof letters-1)*5, "loader font");
static uint16_t panel_row[240] __attribute__((aligned(4)));
static uint8_t panel_range[4] __attribute__((aligned(4)));
static unsigned panel_last;

/* The HAL wait is bounded. A single failure disables the panel until reset.
 * DMA buffers are private even if a transfer never completes. */
static void panel_send(unsigned cmd, const void *data, unsigned size)
{
    if (fm1_lcd_timeouts) return;
    if (size) fm1_lcd_send_data(data,size);
    else fm1_lcd_send_cmd((uint8_t)cmd);
    fm1_lcd_wait();
    fm1_lcd_deselect();
}
static void panel_line(unsigned x, unsigned y, unsigned width)
{
    for (unsigned i=0;i<2 && !fm1_lcd_timeouts;i++) {
        panel_range[1]=i?y:x;
        panel_range[3]=i?y:x+width-1;
        panel_send(0x2a+i,0,0);
        panel_send(0,panel_range,4);
    }
    panel_send(0x2c,0,0);
    panel_send(0,panel_row+x,2*width);
}
static void panel_text(unsigned x, unsigned y, const char *s, uint16_t ink)
{
    unsigned stride=x==12?10:12;
    for (;*s && x<=230;s++,x+=stride) {
        unsigned k=0;
        while (letters[k] && letters[k]!=*s) k++;
        if (!letters[k]) continue;
        for (unsigned j=0;j<5;j++)
            if (shapes[k][j] & (1u << (y/2)))
                panel_row[x+2*j]=panel_row[x+2*j+(stride==12 || j<4)]=ink;
    }
}
static void panel_draw(unsigned percent, int initial)
{
    /* Pixel constants below are RGB565 in panel wire order. */
    char digits[5]="   %";
    digits[0]=percent==100?'1':' ';
    if (percent>=10) digits[1]='0'+percent/10%10;
    digits[2]='0'+percent%10;
    for (unsigned y=initial?0:151;y<(initial?240:182) && !fm1_lcd_timeouts;y++) {
        if (!initial) ldr_poll();
        for (unsigned j=0;j<240;j++) panel_row[j]=0x2208;
        if (y>=10 && y<138) stage_line(panel_row+56,y-10);
        if (y>=151 && y<165) {
            if (initial) panel_text(12,y-151,"INSTALLING " EN_VERSION,0x99ff);
            panel_text(174,y-151,digits,0x89fe);
        } else if (y>=175 && y<182) {
            for (unsigned x=21;x<219;x++) panel_row[x]=x-21<198*percent/100?0x89fe:0x4731;
        } else if (y>=191 && y<205) panel_text(43,y-191,"DO NOT UNPLUG",0x99ff);
        else if (y>=213 && y<227) panel_text(25,y-213,"DO NOT POWER OFF",0x99ff);
        if (initial) panel_line(0,y,240);
        else if (y<165) panel_line(174,y,48);
        else if (y>=175) panel_line(20,y,200);
    }
    panel_last=percent;
}
static void panel_init(void)
{
    /* ST7789 startup, before USB enumeration. Use the conservative SPI clock. */
    fm1_lcd_hw_init();
    fm1_delay_ms(80);
    panel_send(1,0,0); fm1_delay_ms(150);
    panel_send(0x11,0,0); fm1_delay_ms(120);
    panel_send(0x3a,0,0);
    panel_range[0]=0x55;
    panel_send(0,panel_range,1);
    if (fm1_lcd_timeouts) return;
    panel_send(0x36,0,0);
    panel_range[0]=0;
    panel_send(0,panel_range,1);
    panel_send(0x21,0,0);
    panel_send(0x13,0,0);
    panel_draw(0,1);
    panel_send(0x29,0,0);
}
