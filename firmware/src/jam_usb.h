/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
/* USB host and BLE have different interrupt producers. Never share their write cursor. */
enum { USB_JAM_N=32 };
static struct {
    uint32_t packets[USB_JAM_N];
    volatile uint32_t head, tail, overflow;
    volatile uint8_t route;
    uint8_t automatic;
} usb_jam;

static int jam_packet(uint32_t pkt)
{
    unsigned type=(pkt>>8)&240u, cc=(pkt>>16)&127u;
    return type==0x80 || type==0x90 || type==0xe0 ||
        (type==0xb0 && (cc==1 || cc==64 || cc==120 || cc==121 || cc==123));
}

/* Give a computer time to enumerate. Wait for a quiet bus after unplug. */
static int jam_host_wanted(int jam,int configured,int detached,uint32_t quiet_ms)
{
    return jam && !configured && !detached && quiet_ms>=1500u;
}

static int usb_jam_push(uint32_t pkt)
{
    if (!usb_jam.route || !jam_packet(pkt)) return 0;
    if (usb_jam.head-usb_jam.tail>=USB_JAM_N) { usb_jam.overflow++; return 1; }
    usb_jam.packets[usb_jam.head%USB_JAM_N]=pkt;
    RING_PUBLISH();
    usb_jam.head++;
    return 1;
}
