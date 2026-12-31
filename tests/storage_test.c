/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Host test of firmware/src/storage.c against a simulated NOR flash:
 * erase -> 0xFF, program can only clear bits, page writes must not wrap. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static uint8_t nor[0x100000];
static int fail_after = -1;            /* torn-write injection: stop after N programs */

static int st_read(uint32_t off, void *dst, uint32_t n) { memcpy(dst, nor + off, n); return 0; }
static int st_erase(uint32_t off) { memset(nor + off, 0xFF, 4096); return 0; }
static int st_prog(uint32_t off, const void *src, uint32_t n)
{
    const uint8_t *s = src;
    uint32_t i;
    if (fail_after == 0)
        return -9;
    if (fail_after > 0)
        fail_after--;
    if ((off & 0xFFu) + n > 256u) {
        printf("page wrap at %#x\n", off);
        exit(1);
    }
    for (i = 0; i < n; i++)
        nor[off + i] &= s[i];
    return 0;
}
#include "../firmware/src/app/plat.h"     /* AMB-1: the object map */
#include "../firmware/src/storage.c"
#define OBJ_PROJECT0 OBJ_PROJ                  /* AMB-1 has two objects: the project and the panel */
#define OBJ_SETTINGS OBJ_PANEL

static int check(const char *what, int ok)
{
    printf("%-46s %s\n", what, ok ? "ok" : "FAIL");
    return ok ? 0 : 1;
}

/* Inject power loss at each page program, including every commit. */
static int jam_transaction(void)
{
    static uint8_t data[3688], readback[3688];
    for (unsigned base=30;base<=33;base+=3) {
        for (int round=0;round<3;round++) {
            memset(data,0,sizeof data);
            memcpy(data,"JAM2",4);
            data[8]=152; data[9]=8; /* 2200 */
            data[4]=round+1;
            if (round) for (int cut=0;cut<48;cut++) {
                fail_after=cut;
                for (int i=2;i>=0;i--) {
                    data[16]=10*round+i;
                    if (st_save(base+i,data,sizeof data)) break;
                }
                fail_after=-1;
                for (int i=0;i<3;i++)
                    if (st_load(base+i,readback,sizeof readback)!=sizeof readback ||
                        readback[4]!=round || readback[16]!=10*(round-1)+i) return 0;
            }
            for (int i=2;i>=0;i--) {
                data[16]=10*round+i;
                if (st_save(base+i,data,sizeof data)) return 0;
            }
        }
    }
    return st_load(30,readback,sizeof readback)==sizeof readback && readback[4]==3;
}

/* First JAM2 save over a real untagged JAM1 pair. The active tail can
 * be in either object and either physical copy, independent of the head. */
static int jam_upgrade(void)
{
    static uint8_t buf[3688], checkbuf[3688];
    for (unsigned slot=0;slot<2;slot++) for (unsigned copy=0;copy<2;copy++) {
        memset(nor+st_sector(30,0),255,6*4096);
        memset(buf,0,sizeof buf);
        memcpy(buf,"JAM1",4); buf[8]=120; buf[9]=5; buf[14]=slot;
        for(unsigned part=0;part<2;part++) {
            unsigned obj=part?31+slot:30, c=part?copy:1-copy;
            uint32_t base=st_sector(obj,c);
            st_hdr_t h={ST_MAGIC,obj,c,23,3516,st_crc32(buf,3516),{~0u,~0u},0};
            h.hcrc=st_crc32(&h,sizeof h-4);
            memcpy(nor+base,&h,sizeof h);
            memcpy(nor+base+256,buf,3516);
        }
        buf[3]='2'; buf[8]=152; buf[9]=8; buf[14]=0;
        for(int cut=0;cut<=48;cut++) {
            fail_after=cut;
            for (int j=2;j>=0;j--) if (st_save(30+j,buf,sizeof buf)) break;
            fail_after=-1;
            for(unsigned j=0;j<(cut==48?3u:2u);j++) {
                unsigned obj=30+j+(j && cut<48 ? slot : 0);
                if(st_load(obj,checkbuf,sizeof checkbuf)!=(cut==48?3688:3516) ||
                   checkbuf[3]!=(cut==48?'2':'1')) return 0;
            }
        }
    }
    return 1;
}

int main(void)
{
    char a[600], b[600], got[600];
    int bad = 0, n;
    memset(nor, 0xFF, sizeof nor);
    memset(a, 'A', sizeof a);
    memset(b, 'B', sizeof b);
    bad += check("empty flash loads nothing", st_load(OBJ_PROJECT0, got, sizeof got) < 0);
    bad += check("save A", st_save(OBJ_PROJECT0, a, sizeof a) == 0);
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("load returns A", n == (int)sizeof a && !memcmp(got, a, sizeof a));
    bad += check("save B", st_save(OBJ_PROJECT0, b, sizeof b) == 0);
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("load returns B (newer seq)", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    fail_after = 1;                                  /* payload page 1 written, the rest torn */
    st_save(OBJ_PROJECT0, a, sizeof a);
    fail_after = -1;
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("torn save keeps B", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    fail_after = 3;                                  /* all payload pages, header torn */
    st_save(OBJ_PROJECT0, a, sizeof a);
    fail_after = -1;
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("header not written keeps B", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    bad += check("save A again", st_save(OBJ_PROJECT0, a, sizeof a) == 0);
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("load returns A", n == (int)sizeof a && !memcmp(got, a, sizeof a));
    nor[st_sector(OBJ_PROJECT0, 0) + ST_PAYLOAD_OFF + 10] ^= 0x01;   /* bit rot in one copy */
    nor[st_sector(OBJ_PROJECT0, 1) + ST_PAYLOAD_OFF + 10] ^= 0x01;
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("both copies corrupt -> nothing", n < 0);
    bad += check("other objects untouched", st_load(OBJ_PANEL, got, sizeof got) < 0);
    bad += check("settings save/load",
                 st_save(OBJ_SETTINGS, "hello", 5) == 0 && st_load(OBJ_SETTINGS, got, 5) == 5 && !memcmp(got, "hello", 5));
    bad += check("CRC-32 is zlib's (check value 0xCBF43926)", st_crc32("123456789", 9) == 0xCBF43926u);
    memset(nor, 0xFF, sizeof nor);
    st_save(OBJ_PANEL, a, sizeof a);
    st_save(OBJ_PANEL, b, sizeof b);              /* B is newer, in the other copy */
    {
        st_hdr_t h;
        int cur = st_current(OBJ_PANEL, &h);
        nor[st_sector(OBJ_PANEL, (uint32_t)cur) + ST_PAYLOAD_OFF + 300] ^= 0x10;   /* rot in the newer copy */
    }
    n = st_load(OBJ_PANEL, got, sizeof got);
    bad += check("newer copy rotten -> the older one loads", n == (int)sizeof a && !memcmp(got, a, sizeof a));
    bad += check("save over the rotten copy", st_save(OBJ_PANEL, b, sizeof b) == 0);
    n = st_load(OBJ_PANEL, got, sizeof got);
    bad += check("... loads the new data", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    nor[st_sector(OBJ_PANEL, 0) + 8] ^= 0x01;    /* both headers broken */
    nor[st_sector(OBJ_PANEL, 1) + 8] ^= 0x01;
    bad += check("both headers broken -> nothing", st_load(OBJ_PANEL, got, sizeof got) < 0);
    bad += check("JAM slots fit below panel data", st_sector(OBJ_JAM_A,0)==0xCD000u &&
                 st_sector(OBJ_JAM_B1,1)==0xD8000u);
    bad += check("Song names fit below panel", st_sector(OBJ_NAMES,0)==0xD9000u &&
                 st_sector(OBJ_NAMES,1)+4096u<=st_sector(OBJ_PANEL,0));
    {   /* PERF-1 map: every object in a data region, no overlaps */
        uint32_t o, p, ok = 1;
        for (o = 0; o < OBJ_NOBJ; o++) {
            uint32_t a0 = st_sector(o, 0), a1 = st_sector(o, 1) + 4096;
            int in_data = (a0 >= 0x97000 && a1 <= 0xDC000) || (a0 >= 0xDC000 && a1 <= 0xE0000) ||
                          (a0 >= 0xFC000 && a1 <= 0xFF000);   /* PERF-1: the free flash 0x97000 .. 0xDBFFF holds the voices, the player's three and the genres' pieces */
            if (!in_data || a1 - a0 != 8192)
                ok = 0;
            for (p = 0; p < o; p++)
                if (a0 < st_sector(p, 1) + 4096 && st_sector(p, 0) < a1)
                    ok = 0;
        }
        bad += check("objects in data regions, no overlaps", (int)ok);
    }
    bad += check("two full JAM slots, 192 interrupted writes",jam_transaction());
    bad += check("JAM1 upgrade across 192 interrupted writes",jam_upgrade());
    printf("%s\n", bad ? "STORAGE TEST FAILED" : "storage test passed");
    return bad != 0;
}
