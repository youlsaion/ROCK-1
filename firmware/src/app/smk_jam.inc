/* SPDX-License-Identifier: GPL-3.0-only */
/* Main loop only. One active external source, independent of panel keys. */
static jam_input_t smk_keys[MPK_N];
static uint8_t smk_channel[MPK_N];
static uint16_t smk_pedal, smk_deferred;
static uint8_t smk_mod;
static void smk_up(int s)
{
    jam_input_t *key=&smk_keys[s];
    for (int k=0;k<key->n;k++) {
        jr_release(3*(NKEYS+s)+k,en_jam_tick);
        en_note(key->vc,key->out[k],0);
    }
    key->n=0;
    smk_deferred &= ~(1u<<s);
}
static uint8_t smk_usb_input;
static int smk_bend;
static unsigned jam_link_status(void)
{
    return smk_usb_input ? 4 : smk_ready() ? 3 : !smk_started ? 0 : smk_linking() ? 2 : 1;
}
static unsigned jam_usb_status(void)
{
    if (smk_usb_input) return 0;
    if (plat_usb_power()) return 1;
    return 2u+(unsigned)plat_usb_host_state();
}
static void smk_poll(void)
{
    static uint32_t reset, overflow;
    static int active, voice;
    int source=ui.view!=V_JAM || ui.fx_menu ? 0 : smk_usb_input ? 2 : smk_ready() ? 1 : 0;
    int lost=(source==1 && reset!=smk_reset) || (source==2 && overflow!=usb_jam.overflow);
    reset=smk_reset;
    overflow=usb_jam.overflow;
    if (lost || source!=active || voice!=ui.jam_voice) {
        for (int s=0;s<MPK_N;s++) smk_up(s);
        smk_pedal=0;
        if (smk_mod) { en_modw(MPK_VC[voice],0); smk_mod=0; }
        if (smk_bend) { en_bend(MPK_VC[voice],0); smk_bend=0; }
    }
    /* Discard the duplicate radio stream while a wired keyboard is active. */
    if (source!=1 || lost) smk_tail=smk_head;
    if (source!=2 || lost) usb_jam.tail=usb_jam.head;
    active=source;
    voice=ui.jam_voice;
    if (!source) return;
    for (int j=0;j<16;j++) {
        uint32_t packet;
        if (source==2) {
            if (usb_jam.tail==usb_jam.head) break;
            RING_PUBLISH();
            packet=usb_jam.packets[usb_jam.tail%USB_JAM_N];
            RING_PUBLISH();
            usb_jam.tail++;
        } else {
            if (smk_tail==smk_head) break;
            RING_PUBLISH();
            packet=smk_events[smk_tail%SMK_QUEUE];
            RING_PUBLISH();
            smk_tail++;
        }
        int st=(packet>>8)&240, ch=(packet>>8)&15, n=(packet>>16)&127, v=(packet>>24)&127;
        if (st==0xe0) {
            smk_bend=(v<<7 | n)-8192;
            en_bend(MPK_VC[voice],smk_bend);
            continue;
        }
        if (st==0xb0) {
            if (n==1) { smk_mod=v; en_modw(MPK_VC[voice],v); continue; }
            if (n==64 && v>=64) { smk_pedal |= 1u<<ch; continue; }
            if (n==121) {
                smk_mod=smk_bend=0;
                en_modw(MPK_VC[voice],0);
                en_bend(MPK_VC[voice],0);
            }
            smk_pedal &= ~(1u<<ch);
            for (int s=0;s<MPK_N;s++)
                if (smk_channel[s]==ch && (n==120 || n==123 || (smk_deferred>>s&1)))
                    smk_up(s);
            continue;
        }
        int slot=-1;
        for (int s=0;s<MPK_N;s++) {
            if (smk_keys[s].n && smk_channel[s]==ch && smk_keys[s].in==n) {
                if ((st==0x80 || !v) && (smk_pedal>>ch&1))
                    smk_deferred |= 1u<<s; /* record sustained duration, not controller events */
                else smk_up(s);
            }
            if (!smk_keys[s].n && slot<0) slot=s;
        }
        if (st!=0x90 || !v) continue;
        if (slot<0) {
            slot=0;
            for (int s=0;s<MPK_N;s++) if (smk_deferred>>s&1) { slot=s; break; }
            smk_up(slot);
        }
        jam_input_t *key=&smk_keys[slot];
        smk_channel[slot]=(uint8_t)ch;
        jam_external_notes(key,n,voice,ui.jam_ext);
        for (int k=0;k<key->n;k++) {
            jr_down(3*(NKEYS+slot)+k,voice,key->out[k],v>=110);
            en_note_v(key->vc,key->out[k],v);
        }
    }
}
