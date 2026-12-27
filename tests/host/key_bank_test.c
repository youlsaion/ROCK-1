/* SPDX-License-Identifier: GPL-3.0-only
 * Link with web/manager/dsp.c. Run one preset per process to keep the
 * exact same seed, arrangement and transport for each comparison. */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../../web/manager/engine.c"
void monitor_mix(int,int,int,int,int,int);

int main(int argc,char **argv)
{
    assert(argc==2 || argc==3);
    int tone=atoi(argv[1]);
    assert(tone>=0 && tone<EN_NSOUND);
    web_seed(37);
    web_boot();
    monitor_mix(0,0,100,0,0,0);
    int bpm=setup_song(90);
    assert(bpm==104);
    en_set(P_PADTONE,tone);
    int32_t buf[512];
    int count=0, peak=0;
    double energy=0;
    FILE *out=argc==3 ? fopen(argv[2],"wb") : NULL;
    if(argc==3) assert(out);
    for(int block=0;block<5000 && en_jam_tick<3072;block++){
        en_render(buf,256,2800);
        if(en_part!=PART_VERSE)continue;
        if(out)assert(fwrite(buf,sizeof(*buf),512,out)==512);
        count+=256;
        for(int j=0;j<512;j++){
            int x=abs(buf[j]);
            if(x>peak)peak=x;
            energy+=(double)x*x;
        }
    }
    if(out)fclose(out);
    assert(count>405000 && count<409000 && peak<8388607 && peak>8000);
    printf("%2d %-13s %d %.7f\n",tone,EN_PAD_SOUND[tone],peak,energy/(2.*count*8388608.*8388608.));
    en_set(P_REVERB,100);
    en_set(P_SIZE,100);
    en_set(P_PAD_MAN,1);
    monitor_mix(100,100,100,100,100,0);
    const int keys[]={24,60,84,85,96,108};
    for(int pass=0;pass<4;pass++){
        en_shed(pass);
        for(int i=0;i<6;i++){
            en_note_v(EN_V_PAD,keys[i],i%2 ? 127 : 52);
            for(int j=0;j<7;j++)en_render(buf,256,2800);
        }
        for(int i=0;i<6;i++)en_note_v(EN_V_PAD,keys[i],0);
        for(int j=0;j<100;j++)en_render(buf,256,2800);
        assert(en_playing);
        for(int j=0;j<512;j++)assert(buf[j]>-8388608 && buf[j]<8388607);
    }
}
