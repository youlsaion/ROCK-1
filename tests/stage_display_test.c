/* SPDX-License-Identifier: GPL-3.0-only
 * Compile with the loader SPI stub instead of firmware/hal. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint8_t fb[240][480];
static unsigned cmd,x0,x1,y0,n,polls,fault_at;
static unsigned fm1_lcd_timeouts;
static void ldr_poll(void){ polls++; }
static void fm1_lcd_hw_init(void){}
static void fm1_delay_ms(unsigned ms){(void)ms;}
static void fm1_lcd_deselect(void){}
static void fm1_lcd_send_cmd(uint8_t c){assert(!fm1_lcd_timeouts);cmd=c;}
static void fm1_lcd_wait(void){if (++n==fault_at) fm1_lcd_timeouts++;}
static void fm1_lcd_send_data(const void *buf,unsigned size)
{
    const uint8_t *p=buf;
    assert(!fm1_lcd_timeouts);
    if (cmd==42 || cmd==43) {
        assert(size==4 && !p[0] && !p[2] && p[1]<=p[3] && p[3]<240);
        if (cmd==42) {x0=p[1];x1=p[3];}
        else {assert(p[1]==p[3]);y0=p[1];}
    } else if (cmd==44) {
        assert(size==2*(x1-x0+1));
        memcpy(fb[y0]+2*x0,buf,size);
    } else assert(size==1 && (cmd==54 || cmd==58));
}
#include "../firmware/loader/display.h"
int main(int argc,char **argv)
{
    panel_init();
    assert(panel_last==0 && polls==0);
    for (unsigned i=1;i<=100;i++) {
        panel_draw(i,0);
        assert(panel_last==i && polls>=i*21);
        for (unsigned x=0;x<198;x++)
            assert((fb[177][42+x*2]==0xfe)==(x<198*i/100));
        if(i==72 && argc>1){
            FILE *out=fopen(argv[1],"wb");
            assert(out && fwrite(fb,1,sizeof fb,out)==sizeof fb);
            fclose(out);
        }
    }
    for (fault_at=1;fault_at<1500;fault_at+=11) {
        n=fm1_lcd_timeouts=0;
        panel_init();panel_draw(15,0);
        assert(n==fault_at && fm1_lcd_timeouts==1);
    }
    puts("Loader LCD: 0..100%, bounds, polling and injected SPI timeouts OK");
}
