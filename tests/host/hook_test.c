/* SPDX-License-Identifier: GPL-3.0-only */
#include "amb.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
void en_midi_out(uint32_t status,uint32_t n,uint32_t v) { (void)status;(void)n;(void)v; }

static void check(int seed,unsigned char *line)
{
    uint8_t form[12]={0x52,0xb2,3,PART_CHORUS|(PART_CHORUS<<3)|(PART_CHORUS<<6 & 255),PART_CHORUS>>2};
    uint16_t take[TK_N]={TK_GENERATE,0,65,TK_NORMAL,75,25,30,25};
    take[TK_ID]=seed;
    take[TK_LOCK]=1;
    en_init(); en_order(form); en_song_mode(1); en_take_load(take); en_set(P_SWING,0);
    en_clock(EN_CLK_START);
    int32_t out[512];
    int count=0;
    for (int i=0;i<384;i++) {
        int before=en_cm_count;
        for (int k=0;k<6;k++) en_clock(EN_CLK_TICK);
        en_render(out,256,3072);
        assert(en_part==PART_CHORUS && en_part_bar==1+(i/16)%8);
        line[i]=en_cm_count==before ? 0 : en_cm_note;
        count+=line[i]!=0;
    }
    assert(count>=25);
    assert(!memcmp(line,line+128,128));
    assert(!memcmp(line,line+256,124));
    assert(line[380] && !line[124]);
}
int main(void)
{
    unsigned char a[384],b[384];
    check(137,a);check(937,b);
    assert(memcmp(a,b,128));
    puts("Chorus contour, recall, final response and new seed passed");
}