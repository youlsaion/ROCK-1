/* SPDX-License-Identifier: GPL-3.0-only
 * Link with web/manager/dsp.c. One fresh process per stem, same band seed.
 * 0..9 bass, 10..31 kits, 32 keys. Optional raw output: stereo s32, 24-bit range. */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../../web/manager/engine.c"
void monitor_mix(int,int,int,int,int,int);

int main(int argc,char **argv)
{
    if(argc!=2 && argc!=3) return 2;
    int i=atoi(argv[1]), kit=i-EN_NBASS;
    if(i<0 || kit>EN_NKIT) return 2;
    web_seed(37); web_boot();
    monitor_mix(kit>=0 && kit<EN_NKIT ? 100:0,kit<0 ? 100:0,kit==EN_NKIT ? 100:0,0,0,0);
    if(setup_song(1)!=110) return 1;
    if(kit<0) en_set(P_DR_INST,i);
    else if(kit<EN_NKIT){
        en_set(P_KIT_KICK,kit);en_set(P_KIT_SNARE,kit);
        en_set(P_KIT_HAT,kit);en_set(P_KIT_PERC,kit);
    }
    int32_t buf[512];
    int count=0, peak=0, cue=0;
    double energy=0;
    FILE *out=argc==3 ? fopen(argv[2],"wb") : NULL;
    if(argc==3 && !out) return 1;
    /* Include a rim response, a half-open accent and a short tom fill. */
    static const unsigned hits[][3]={{432,2,70},{720,4,104},{1056,1,39},
                                    {1392,5,80},{1440,5,109},{1488,1,115}};
    for(int block=0;block<4000 && en_jam_tick<3072;block++){
        if(cue<6 && en_jam_tick>=1536+hits[cue][0]){
            en_drum_tap(hits[cue][1],hits[cue][2]); cue++;
        }
        en_render(buf,256,2800);
        if(en_part!=PART_VERSE) continue;
        if(out && fwrite(buf,sizeof(*buf),512,out)!=512) return 1;
        count+=256;
        for(int j=0;j<512;j++){
            assert(buf[j]>-8388608 && buf[j]<8388607);
            int x=abs(buf[j]);
            if(x>peak) peak=x;
            energy+=(double)x*x;
        }
    }
    if(out && fclose(out)) return 1;
    assert(count>383000 && count<386000 && peak>8000 && cue==6);
    printf("%2d %-12s %d %d %.8f\n",i,kit<0 ? EN_DRONE_SOUND[i] : kit==EN_NKIT ? "Keys" : EN_KIT_NAME[kit],count,peak,energy/(2.*count*8388608.*8388608.));
    return 0;
}
