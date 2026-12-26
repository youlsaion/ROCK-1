/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#define ROCK_SMK 1
#define FELUCCA_BLE_STUB 1
#define RING_PUBLISH() __asm__ volatile("" ::: "memory")
static void fm1_ble_irqs_hold(int hold) { (void)hold; }
#include "../../firmware/src/smk_ble.inc"
#include "../../web/emu/amb_web.c"
static void send_key(uint8_t st,uint8_t n,uint8_t v)
{
    uint8_t msg[]={0x80,0x80,st,n,v};
    ble_att_midi_packet(msg,sizeof msg);
    smk_poll();
}
int main(void)
{
    assert(!jam_host_wanted(0,0,0,2000) && !jam_host_wanted(1,1,0,2000));
    assert(!jam_host_wanted(1,0,1,2000) && !jam_host_wanted(1,0,0,1499));
    assert(jam_host_wanted(1,0,0,1500));
    assert(!usb_jam_push(0x643c9009u)); /* outside JAM */
    uint8_t addr[]={7,6,5,4,3,192};
    uint8_t report[]={0,17,1,2,3,4,5,6,10,9,'S','M','K','-','2','5',' ','I','I'};
    web_boot();run_ms(UI_SPLASH_MS+1900);
    ble_init(addr,1);ble_ll_scan(1);ble_enable(1);smk_started=1;
    assert(ble_ll_scanning());
    /* A familiar name without a standard MIDI service must not trigger a link. */
    ble_ll_hw_adv_report(report,sizeof report,50,37);smk_scan(1200);
    assert(ble_ll_scanning());
    /* A different brand exposes the UUID only in its scan response. */
    report[10]='X';
    uint8_t adv[26]={4,24,1,2,3,4,5,6,17,7};
    ble_cpy(adv+10,BLE_UUID_MIDI_SVC,16);
    ble_ll_hw_adv_report(report,sizeof report,50,37);
    ble_ll_hw_adv_report(adv,sizeof adv,50,37);smk_scan(1300);
    assert(ble_ll_initiating());
    smk_scan(1400);smk_scan(14000);
    assert(ble_ll_scanning());
    smk_scan(14100);
    /* An unresponsive peer must not starve a second, unnamed keyboard. */
    adv[0]=0;adv[9]=6;
    ble_ll_hw_adv_report(adv,sizeof adv,50,37);smk_scan(14400);
    assert(ble_ll_scanning());
    adv[2]=9;
    ble_ll_hw_adv_report(adv,sizeof adv,50,37);smk_scan(14500);
    assert(ble_ll_initiating() && bcen.peer.addr[0]==9);
    ble_central_cancel();smk_scan(14600);
    adv[2]=10;adv[9]=0x21;
    adv[10]^=1;
    ble_ll_hw_adv_report(adv,sizeof adv,50,37);smk_scan(14900);
    assert(ble_ll_scanning());
    adv[10]^=1;
    ble_ll_hw_adv_report(adv,sizeof adv,50,37);smk_scan(15000);
    assert(ble_ll_initiating());
    ble_central_cancel();smk_scan(15100);
    /* SMK-25 II hardware advertises MIDI before sending its name. */
    adv[2]=1;adv[9]=7;
    ble_ll_hw_adv_report(adv,sizeof adv,50,37);smk_scan(15500);
    assert(ble_ll_initiating());
    /* The host has no RF. Simulate completion of service discovery. */
    bcen.st=BLE_CS_READY;
    send_key(0x90,60,100);assert(!smk_keys[0].n);
    web_buttons(1u<<B_ARP);run_ms(70);web_buttons(0);run_ms(90);
    assert(ui.view==V_JAM && !en_playing);
    assert(ui.jam_ext==0);
    send_key(0x90,65,100); assert(smk_keys[0].out[0]==65);
    send_key(0xb0,64,127);send_key(0x80,65,0); assert(smk_deferred && smk_keys[0].n);
    send_key(0xb0,1,82);assert(smk_mod==82 && smk_keys[0].n);
    send_key(0xb1,64,0);assert(smk_keys[0].n);
    send_key(0xb0,64,0);assert(!smk_keys[0].n && !smk_deferred);
    send_key(0xb0,121,0);assert(!smk_mod);
    web_enc(EN_K4,1);run_ms(70);assert(ui.jam_ext==1);
    /* Same white-key degrees and distinct accidentals on the panel,
     * BLE and USB, including the formerly duplicated E/F pair. */
    for (int wired=0;wired<2;wired++) {
        smk_usb_input=usb_jam.route=wired;
        smk_poll();
        uint8_t seen[128]={0};
        for (int i=0;i<NKEYS;i++) {
            int pitch=53+i;
            uint8_t mapped[4];
            assert(jam_notes(i,mapped)==1);
            if (wired) { assert(usb_jam_push(0x64009009u | pitch<<16)); smk_poll(); }
            else send_key(0x90,pitch,100);
            assert(smk_keys[0].n==1 && smk_keys[0].out[0]==mapped[0]);
            assert(!seen[mapped[0]]++);
            if (wired) { assert(usb_jam_push(0x8008u | pitch<<16)); smk_poll(); }
            else send_key(0x80,pitch,0);
            assert(!smk_keys[0].n);
        }
    }
    smk_usb_input=usb_jam.route=0;smk_poll();
    puts("All 27 JAM SCALE keys match across panel, BLE and USB");
    web_enc(EN_K4,-1);run_ms(70);assert(!ui.jam_ext);
    /* USB host feeds the same MIDI queue. MPK routes channel 1 to JAM VOX. */
    ui.min_pads=3;
    min_q[mi_w++ % MQ]=0x643c9009u; run_ms(150);
    assert(mpk[0].n && en_cm_level>.01f);
    min_q[mi_w++ % MQ]=0x003c8008u; run_ms(700);
    assert(!mpk[0].n && en_cm_level<.001f);
    ui.min_pads=0;
    usb_jam.route=1;
    smk_usb_input=1;
    assert(!usb_jam_push(0x7f0bb00bu)); /* foot CC still uses the mapped input */
    assert(usb_jam_push(0x643c9009u));
    smk_poll();run_ms(150);
    assert(smk_keys[0].n && en_cm_level>.01f && jam_link_status()==4);
    assert(usb_jam_push(0x7f7fe00eu));smk_poll();assert(smk_bend==8191);
    smk_usb_input=0;smk_poll();run_ms(700);
    assert(!smk_bend && !smk_keys[0].n && en_cm_level<.001f);
    send_key(0x95,60,110);run_ms(150);
    assert(smk_keys[0].n && en_cm_level>.01f);
    send_key(0x95,60,0);run_ms(700);
    assert(!smk_keys[0].n && en_cm_level<.001f);
    ui.jam_voice=JAM_KEYS;ui.jam_ext=2;smk_poll();
    send_key(0x90,62,90);assert(smk_keys[0].n==3);
    send_key(0x80,62,20);assert(!smk_keys[0].n);
    send_key(0x90,62,90);send_key(0xb0,123,0);assert(!smk_keys[0].n);
    send_key(0x90,62,90);bcen.st=BLE_CS_IDLE;smk_poll();assert(!smk_keys[0].n);
    bcen.st=BLE_CS_READY;send_key(0x90,62,90);set_view(V_TEMPO);smk_poll();
    assert(!smk_keys[0].n);
    set_view(V_JAM);ui.jam_voice=JAM_BASS;ui.jam_ext=0;smk_poll();
    web_buttons(1u<<B_REC);run_ms(70);web_buttons(0);run_ms(90);
    for (int i=0;i<600 && !en_playing;i++) run_ms(20);
    assert(en_playing);
    send_key(0x90,48,120);run_ms(450);send_key(0x80,48,0);
    assert(jr_page[0].h.count==1 && jr_duration(jr_at(0))>1 && (jr_at(0)->key&128));
    send_key(0x90,52,100);
    for (int i=0;i<=SMK_QUEUE;i++) ble_app_midi_in(0x643c9009,0,0);
    smk_poll();assert(!smk_keys[0].n && smk_head==smk_tail);
    unsigned before=jr_page[0].h.count;
    assert(before==2); /* both BLE notes, including the one released by overflow */
    smk_usb_input=1;
    assert(usb_jam_push(0x78309009u));
    send_key(0x90,48,120);run_ms(300);
    assert(jr_page[0].h.count==before+1 && smk_keys[0].n==1);
    assert(usb_jam_push(0x7f40b00bu));
    assert(usb_jam_push(0x00309009u));smk_poll();
    assert(smk_keys[0].n && smk_deferred);
    run_ms(240);
    assert(usb_jam_push(0x0040b00bu));smk_poll();
    assert(!smk_keys[0].n && jr_duration(jr_at(before))>1 && (jr_at(before)->key&128));
    assert(jr_at(before)->key==jr_at(0)->key);
    ui.jam_voice=JAM_KEYS;ui.jam_ext=2;
    assert(usb_jam_push(0x643c9209u));smk_poll();run_ms(150);
    assert(smk_keys[0].n==3 && jr_page[0].h.count==before+4);
    assert(usb_jam_push(0x007bb20bu));smk_poll();assert(!smk_keys[0].n);
    assert(usb_jam_push(0x643c9209u));smk_poll();run_ms(150);
    for (int i=0;i<=USB_JAM_N;i++) usb_jam_push(0x643c9209u);
    smk_poll();assert(!smk_keys[0].n && usb_jam.head==usb_jam.tail);
    smk_usb_input=0;smk_poll();send_key(0x90,60,100);
    assert(smk_keys[0].n==3 && jam_link_status()==3);
    set_view(V_TEMPO);smk_poll();assert(!smk_keys[0].n);
    puts("USB JAM host role, USB precedence, recording, bend, chords, release and BLE fallback OK");
    puts("JAM recording, accent, overflow OK");
    puts("SMK scan, retry, BLE MIDI, stopped VOX, chord, release OK");
}
