/* SPDX-License-Identifier: GPL-3.0-only
 * Browser input is serialized by the AudioWorklet. Reuse the FM-1's wired
 * JAM queue, voicing, recording and sustain. There is no radio producer. */
#define RING_PUBLISH() ((void)0)
#include "jam_usb.h"
enum { SMK_QUEUE=1, smk_started=0, smk_reset=0, smk_head=0 };
static unsigned smk_tail, smk_events[1];
static int smk_ready(void) { return 0; }
static int smk_linking(void) { return 0; }
#include "app/smk_jam.inc"
#undef RING_PUBLISH

#define WEB_API __attribute__((used,visibility("default")))
WEB_API int web_jam(void) { return ui.view==V_JAM && !ui.fx_menu && !ui.splash; }
WEB_API void web_midi(unsigned packet)
{
    if (!packet) {
        usb_jam.overflow++;
        smk_poll();
        return;
    }
    if (!web_jam()) return;
    smk_poll();
    usb_jam_push(packet);
    smk_poll();
}
WEB_API int web_busy(void)
{
    return ui.splash || en_playing || en_count_beat || jr.recording || jr.armed ||
        jr.dirty || ui.store_wait || manager.queued || ui.song_menu || ui.keys ||
        ui.btn || project_pending() || song_dirty;
}
WEB_API int web_record_size(void) { return sizeof(song_row_t); }
static uint8_t web_scratch[PLAT_STORE_MAX];
WEB_API uint8_t *web_buffer(void) { return web_scratch; }
WEB_API int web_valid(unsigned id,unsigned n)
{
    return id<OBJ_NOBJ && n && n<=sizeof web_scratch && ui_restore_valid(id,web_scratch,n);
}
/* Only create an empty personal slot. Use the very same revision, order,
 * length and row checks as a USB transfer, then select the saved copy. */
WEB_API int web_import(unsigned schema)
{
    if (web_busy()) return -4;
    int index=free_song();
    if (index<0) return -1;
    if (!song_read(index/SONG_ROWS)) return -5;
    unsigned n=24+sizeof(song_row_t)+EN_SECTION_BYTES+3;
    uint8_t *p=web_scratch;
    p[0]=schema==6 ? 6 : 5;
    p[1]=index+1;
    p[2]=0;
    wr32(p+16,compose_check(&song_bank,song_bytes(&song_bank)));
    wr32(p+20,compose_check(p+24,n-24));
    int rc=ui_create_song(p,n,title_revision);
    if (rc) return -rc;
    ui.song_index=index;
    load_song(0);
    return index+1;
}
#undef WEB_API
