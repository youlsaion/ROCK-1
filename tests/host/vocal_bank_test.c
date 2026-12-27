/* SPDX-License-Identifier: GPL-3.0-only
 * Link with web/manager/dsp.c. Render four bars each of verse and chorus.
 * Use one process per tone, or VOX_COUNT for the accompaniment alone. */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../../web/manager/engine.c"
void monitor_mix(int,int,int,int,int,int);
int main(int argc,char **argv)
{
    if(argc!=3) return 2;
    int tone=atoi(argv[1]), band=tone==VOX_COUNT;
    if(tone<0 || tone>VOX_COUNT) return 2;
    web_seed(37); web_boot();
    monitor_mix(100*band,100*band,100*band,band?0:100,0,0);
    if(setup_song(1)!=110) return 1;
    en_take_set(TK_MODE,TK_SESSION);
    en_take_set(TK_TONE,band?0:tone);
    en_take_set(TK_MIX,TK_NORMAL);
    en_take_set(TK_LEVEL,82);
    FILE *f=fopen(argv[2],"wb");
    if(!f) return 1;
    int32_t buf[512];
    int count[2]={0},peak[2]={0},last=-1;
    for(int j=0;j<15000 && count[1]<385024;j++){
        en_render(buf,256,2800);
        int i=en_part==PART_CHORUS;
        if((!i && en_part!=PART_VERSE) || count[i]>=385024) continue;
        if(last!=en_cm_count){
            printf(" %d:%d:%d",i,count[i],en_cm_note);
            last=en_cm_count;
        }
        for(int k=0;k<512;k++){
            assert(buf[k]>-8388608 && buf[k]<8388607);
            if(abs(buf[k])>peak[i]) peak[i]=abs(buf[k]);
        }
        if(fwrite(buf,sizeof(*buf),512,f)!=512) return 1;
        count[i]+=256;
    }
    if(fclose(f)) return 1;
    for(int i=0;i<2;i++) assert(count[i]==385024 && peak[i]>8000);
    fprintf(stderr,"tone %d peaks %d %d\n",tone,peak[0],peak[1]);
    return 0;
}
