/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
enum { S_DEVCTL, S_POWER, S_FRAME1, S_FRAME2, UH_MSG_LOW, UH_MSG_NOMIDI, UH_MSG_MIDI, UH_D_ADDR, UH_FIRST_ADDR };
typedef int uh_midi_t;
static struct { unsigned attempt,recovering,low_speed,tried,msg,retry_ms,frames,next_addr,hub_addr; } uh;
static struct { unsigned line,devctl,step,root; } uh_d;
static unsigned fm1_ms, clock_on, probes, answer, unsupported, started, mode, line;
static unsigned sie_rd(unsigned r) {
    if (r==S_DEVCTL) return mode;
    if (!clock_on) return 0;
    return r==S_FRAME1 ? fm1_ms&255 : (fm1_ms>>8)&7;
}
static void sie_wr(unsigned r,unsigned v) { if(r==S_DEVCTL) mode=v; }
static void uh_wait(unsigned t) { fm1_ms+=t; }
static unsigned fm1_usb_line(void) { return line; }
static int uh_probe(int depth,uh_midi_t *m) {
    probes++;
    if (unsupported) { uh_d.root=2;return 0; }
    return uh.attempt==answer;
}
static void uh_start_ep(uh_midi_t *m) { started++; }
#include "usb_host_probe.inc"
static void run(unsigned first,unsigned success,unsigned other) {
    uh=(__typeof__(uh)){0};
    probes=started=0; mode=1;line=2;unsupported=other;answer=success;
    uh_begin_probe();
    for(int i=1;i<=5 && uh.recovering;i++) {
        assert(uh.attempt==(unsigned)i && uh.retry_ms>fm1_ms);
        clock_on=(unsigned)i>=first;
        fm1_ms=uh.retry_ms;
        uh_finish_probe();
    }
    assert(!uh.recovering);
}
int main(void) {
    run(1,1,0);assert(started && probes==1 && mode==1);
    run(2,2,0);assert(started && probes==1 && mode==1);
    run(1,4,0);assert(started && probes==4 && mode==3);
    run(1,0,0);assert(!started && probes==5 && uh.tried);
    run(8,0,0);assert(!started && probes==1 && !uh.frames && uh.tried);
    run(1,0,1);assert(!started && probes==1 && uh.tried);
    puts("root USB retry, missing frames, slow response, no MIDI and retry limit OK");
}
