/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <math.h>
#define EN_COMPACT_ROOM 1
#include "../../firmware/src/dsp/amb.c"
void en_midi_out(uint32_t s,uint32_t a,uint32_t b) { (void)s;(void)a;(void)b; }

static int response(int type,int width,int size,int damping)
{
    plate_init();
    par[P_RV_TYPE]=type; par[P_RV_DAMP]=damping; par[P_RV_X]=width;
    reverb_set();
    pl_decay=.6f+.00375f*size;
    rv_job_t job={.n=128,.r0=0};
    dl[L_PRE].b[0]=8192;
    int first=-1,last=0;
    double energy=0,tail=0,stereo=0;
    for (int t=0;t<8*EN_SR;t+=128) {
        room_job(&job);
        dl[L_PRE].b[0]=0;
        for(int i=0;i<128;i++) {
            float l=rv_wl[i],r=rv_wr[i];
            assert(isfinite(l) && isfinite(r) && fabsf(l)<1 && fabsf(r)<1);
            double e=l*l+r*r;
            if (e>1e-8 && first<0) first=t+i;
            if (e>1e-6) last=t+i;
            if(t>7*EN_SR)tail+=e;
            energy+=e;
            stereo+=(l-r)*(l-r);
        }
    }
    printf("type=%d width=%d size=%d damp=%d onset=%d last=%d energy=%.4g tail=%.4g\n",
           type,width,size,damping,first,last,energy,tail);
    assert(first>0 && energy>0.001 && (width ? stereo>0.001 : stereo==0));
    assert(tail<energy*.001);
    return last;
}
int main(void)
{
    en_init();
    int previous=0;
    for(int i=0;i<4;i++) {
        int last=response(i,60,70,47);
        assert(last>previous);previous=last;
        response(i,0,0,100);
        response(i,100,100,0);
    }
    rv_job_t job={.n=128,.r0=0};
    for(int i=0;i<4;i++){
        rv_type=i;
        for(int j=0;j<5;j++) room_job(&job);
        assert(room_type==i && room_gain==1.0f);
    }
}
