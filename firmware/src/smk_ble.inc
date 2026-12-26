/* SPDX-License-Identifier: GPL-3.0-only
 * ROCK-1 receive-only BLE MIDI central. No advertising or phone pairing UI.
 * Stack integration follows Charles Vestal's fm1-base, device/bt_own.c. */
/* Keep link and MIDI handling, omit the optional RF trace rings on device. */
#if !defined(EN_HOST) && !defined(BLE_DIAG) && !defined(FELUCCA_BLE_DIAG)
#define BLE_DIAG 0
#endif
#define BLE_CENTRAL 1
#define BLE_SCAN_RING 8u
#define BLE_LL_TX_RING 512u
/* Allow for the audio ISR during the first transmit window. */
#define BLE_CENTRAL_INTERVAL 6u
#define ROCK_FIXED_BLE_INTERVAL 1
#define BLE_CENTRAL_WINSIZE 5u
#define BLE_SCAN_INTERVAL 64u
#define BLE_SCAN_WINDOW 16u
#define FM1_RF_WIFI_IQ 0
#include "ble/ble_stack.c"
#include "jam_usb.h"

static struct ble_scan_tab smk_tab __attribute__((section(".pool")));
enum { SMK_QUEUE=32 };
static uint32_t smk_events[SMK_QUEUE] __attribute__((section(".pool")));
static volatile uint32_t smk_head, smk_tail, smk_reset;
static uint8_t smk_started;
static volatile uint32_t smk_links, smk_losses, smk_last_loss, smk_last_rx, smk_last_evt;
static uint32_t smk_tries, smk_timeouts, smk_seen, smk_last_error;
static int ble_app_midi_peek(uint32_t *p,uint32_t *t) { return 0; }
static void ble_app_midi_pop(void) {}
static void ble_app_state(void)
{
    static uint8_t ready;
    if (ble_central_state()==BLE_CS_READY) {
        if (!ready) smk_links++;
        ready=1;
    } else {
        if (ready) {
            smk_losses++;
            smk_last_rx=(bll.t_rx-bll.t_start)/1000u;
            smk_last_evt=bll.last_evt;
            smk_last_loss=ble_central_fail() | (ble_central_code()<<8);
        }
        ready=0;
        smk_reset++;
    }
}
static void ble_app_central_keys(const struct ble_keys *k) {}
static void ble_app_bond(const uint8_t r[8],uint16_t d,const uint8_t k[16]) {}
static void ble_app_peer_id(const uint8_t k[16],const uint8_t a[6],uint8_t r) {}
static void ble_app_midi_in(uint32_t pkt,uint16_t ts,uint16_t last)
{
    if (ble_central_state()!=BLE_CS_READY) return;
    if (!jam_packet(pkt)) return;
    if (smk_head-smk_tail>=SMK_QUEUE) { smk_reset++; return; }
    smk_events[smk_head%SMK_QUEUE]=pkt;
    RING_PUBLISH();
    smk_head++;
}
static int smk_linking(void) { return ble_central_state()!=BLE_CS_IDLE; }
static int smk_ready(void) { return smk_started && ble_central_state()==BLE_CS_READY; }
#if !FELUCCA_BLE_STUB
static uint8_t smk_pending;
static void smk_start(void)
{
    static const struct ble_rf_trims trims={{11,11},{1,7,4,7,11,1,7},{0},{0}};
    uint32_t x=plat_seed(), y=fm1_ticks();
    uint8_t addr[6]={x,x>>8,x>>16,x>>24,y,(y>>8)|192u};
    ble_zero((uint8_t *)&bb,sizeof bb);
    bscan.w=bscan.r=0;
    ble_scan_clear(&smk_tab);
    ble_init(addr,1);
    ble_hw_wl82_attach();
    fm1_rf_cal_on=1;
    fm1_wdt_feed();
    if (!ble_hw_wl82_start(&trims)) return;
    smk_pending=1;
}
/* Leave the baseband IRQs masked through CPU1 startup and the first audio
 * blocks. The foreground scan starts after the transport has settled. */
static void smk_begin_scan(uint32_t now)
{
    if (!smk_pending || now<2000u) return;
    smk_pending=0;
    ble_ll_scan(1);
    ble_enable(1);
    fm1_ble_irqs_hold(0);
    smk_started=1;
}
#endif
static void smk_scan(uint32_t now)
{
    static uint32_t since,aged,probe;
    static uint8_t prev;
    /* Let other controllers through after a failed setup. Only keep the
     * previous address in RAM, never a name or a manufacturer list. */
    static uint8_t last[6], last_random, retry;
    if (!smk_started) return;
    uint8_t state=ble_central_state();
    if (prev!=state) {
        if (state==BLE_CS_IDLE) retry=prev!=BLE_CS_READY;
        prev=state;
        since=probe=now;
        ble_scan_clear(&smk_tab);
    }
    if (state==BLE_CS_READY && now-probe>=3000u) {
        /* Read the subscription descriptor without sending notes to the keyboard. */
        fm1_ble_irqs_hold(1);
        if (ble_central_state()==BLE_CS_READY && !bgc.probing && bgc.cccd) {
            uint8_t req[3]={0x0a};
            ble_wr16(req+1,bgc.cccd);
            if (ble_ll_send(L2CAP_CID_ATT,req,3)) bgc.probing=1;
        }
        fm1_ble_irqs_hold(0);
        probe=now;
    }
    if (state!=BLE_CS_IDLE) {
        if (state!=BLE_CS_READY && now-since>12000u) {
            fm1_ble_irqs_hold(1);
            smk_timeouts++;
            ble_central_cancel();
            fm1_ble_irqs_hold(0);
            since=now;
        }
        return;
    }
    if (now-aged>=1000) { ble_scan_age(&smk_tab,now); aged=now; }
    uint8_t pdu[40],n; uint16_t rssi;
    for (int k=0;k<8 && (n=ble_ll_scan_take(pdu,&rssi));k++)
    {
        smk_seen++;
        ble_scan_add(&smk_tab,pdu,n,rssi,now);
    }
    if (ble_central_fail()) smk_last_error=ble_central_fail() | (ble_central_code()<<8);
    if (now-since<250u) return;
    for (unsigned i=0;i<BLE_SCAN_N;i++) {
        struct ble_found *f=&smk_tab.e[i];
        if (!f->used || !f->midi || now-f->seen_ms>1000u) continue;
        if (retry && now-since<1000u && last_random==f->addr_rand && ble_eq(last,f->addr,6)) continue;
        struct ble_peer peer;
        ble_zero((uint8_t *)&peer,sizeof peer);
        ble_cpy(peer.addr,f->addr,6);
        peer.addr_rand=f->addr_rand;
        fm1_ble_irqs_hold(1);
        if (ble_central_connect(&peer)) {
            ble_cpy(last,peer.addr,6);
            last_random=peer.addr_rand;
            prev=BLE_CS_CONNECTING;
            smk_tries++;
        }
        fm1_ble_irqs_hold(0);
        ble_scan_clear(&smk_tab);
        since=now;
        break;
    }
}
