/* SPDX-License-Identifier: GPL-3.0-only */
/* ROCK-1 root enumeration. See felucca-bsp chip/usb_host.c and Flutter's
 * observation that the first reset can leave SOF stopped on the FM-1.
 * Keep the existing session-only mode first. Retry unanswered devices with
 * longer recovery, then try the SDK host-request mode. No VBUS drive. */
static void uh_begin_probe(void)
{
    uint8_t devctl=(uint8_t)sie_rd(S_DEVCTL);
    if (devctl&0x20u) {
        uh.low_speed=uh.tried=1;
        uh.msg=UH_MSG_LOW;
        return;
    }
    uh.attempt++;
    if (uh.attempt==3) sie_wr(S_DEVCTL,0x03u);
    uint8_t power=uh.attempt<=2 ? 0x40u : 0;
    sie_wr(S_POWER,power | 8u);
    uh_wait(60);
    sie_wr(S_POWER,power);
    /* Wait in the main loop so BLE notes and panel input keep flowing. */
    uh.retry_ms=fm1_ms+(100u<<(uh.attempt-1u));
    uh.recovering=1;
}

static uint32_t uh_frame_id(void)
{
    return sie_rd(S_FRAME1) | ((sie_rd(S_FRAME2)&7u)<<8);
}

static void uh_finish_probe(void)
{
    uh_midi_t m;
    uint32_t frame=uh_frame_id();
    uh_wait(4);
    uh.frames=frame!=uh_frame_id();
    uh.recovering=0;
    uh.next_addr=UH_FIRST_ADDR;
    uh_d=(__typeof__(uh_d)){0};
    uh_d.line=(uint8_t)fm1_usb_line();
    uh_d.devctl=(uint8_t)sie_rd(S_DEVCTL);
    if (!uh_d.line) { uh.attempt=0; return; }
    if ((uh.frames || uh.attempt>=5) && uh_probe(0,&m)) {
        uh_start_ep(&m);
        uh.msg=UH_MSG_MIDI;
        uh.tried=0;
        return;
    }
    /* Never keep resetting a recognized hub or an unsupported MIDI interface. */
    if (uh.attempt<5 && (!uh_d.root || (uh_d.step==UH_D_ADDR && !uh.hub_addr))) {
        uh_begin_probe();
        return;
    }
    uh.msg=UH_MSG_NOMIDI;
    uh.tried=1;
}
