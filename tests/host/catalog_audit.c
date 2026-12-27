/* SPDX-License-Identifier: GPL-3.0-only
 * Run one factory slot per process. Monitor stereo PCM during the actual
 * manager export pass, keeping MIDI events for offline checks. */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "amb.h"
static int peak, hot, quiet, longest, frames, clip, excerpt[8];
static double energy;
static FILE *sample;
static void inspect(int32_t *buf,uint32_t n,uint32_t gain)
{
    en_render(buf,n,gain);
    if(!en_playing) return;
    int max=0;
    for(unsigned i=0;i<n*2;i++){
        int x=abs(buf[i]);
        if(x>max) max=x;
        if(x>=8388607) clip++;
        energy+=(double)x*x;
    }
    frames+=n;
    if(max>peak) peak=max;
    if(max>8000000) hot++;
    quiet=max<840 ? quiet+n : 0;
    if(quiet>longest) longest=quiet;
    if(sample && en_part<8 && excerpt[en_part]<44100*3){
        excerpt[en_part]+=n;
        for(unsigned i=0;i<n;i+=4){
            int sum=0;
            for(int j=0;j<8;j++) sum+=buf[i*2+j];
            int16_t v=sum/2048;
            fwrite(&v,2,1,sample);
        }
    }
}
#define en_render inspect
#include "../../web/manager/engine.c"
int main(int argc,char **argv)
{
    assert(argc>=2);
    int id=atoi(argv[1]); assert(id>=0 && id<220);
    web_seed(37);web_boot();
    int bpm=setup_song(id);assert(bpm>0);
    if(argc>2) sample=fopen(argv[2],"wb");
    int done=0;
    for(int i=0;i<1024 && !done;i++) done=render_pass();
    assert(done==1 && change_n && used && frames && !overflow);
    if(sample) fclose(sample);
    printf("%d,%s,%d,%d,%d,%d,%d,%d,%d,%g,%d,%d\n",id,factory_title(id),bpm,frames,peak,clip,hot,longest,quiet,energy/(frames*2.),time_now(),meter_id());
    for(unsigned i=0;i<change_n;i++)printf("C,%u,%u,%s\n",changes[i].tick,changes[i].part,changes[i].chord);
    for(unsigned i=0;i<used;i++)printf("E,%u,%u\n",events[i][0],events[i][1]);
}
