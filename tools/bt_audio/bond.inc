/* Private one-sector journal. No OBJ number: never exported to Song Manager. */
#define RADIO_BASE 0xDB000u
#define RADIO_MAGIC 0x31425452u
typedef struct {
    uint32_t magic;
    uint16_t lag;
    uint8_t enabled, automatic, valid, own[6];
    struct bta_mem last;
    uint32_t crc;
} radio_record;
_Static_assert(sizeof(radio_record)<=256 && RADIO_BASE+4096==0xDC000u,"radio layout");
static radio_record radio_cfg;
static unsigned radio_slot, radio_dirty, radio_error, forget_pending;
static uint32_t radio_changed;
static void radio_changed_now(void) { radio_dirty=1; radio_changed=fm1_ms; }
static int record_ok(const radio_record *a)
{
    return a->magic==RADIO_MAGIC && a->lag<=500 && a->enabled<=1 &&
        a->automatic<=1 && a->valid<=1 && a->last.bonded<=1 && !a->last.name[16] &&
        a->crc==st_crc32(a,sizeof(*a)-4);
}
static void radio_load(void)
{
    radio_cfg.magic=RADIO_MAGIC;
    radio_cfg.automatic=1;
    if (!flash_ok) {radio_error=1;return;}
    for (unsigned i=0;i<16;i++) {
        radio_record r;
        if (st_read(RADIO_BASE+256*i,&r,sizeof r)) {radio_error=1;return;}
        if (r.magic==0xffffffffu) continue;
        radio_slot=i+1;
        if (record_ok(&r)) radio_cfg=r;
        else if (r.magic!=RADIO_MAGIC) {radio_error=1;return;}
    }
    if (radio_cfg.valid) {
        ble_cpy(bta.own,radio_cfg.own,6);
        bta.own_set=1;
        bta.mem[0]=radio_cfg.last;
        bta.nmem=1;
    }
}
static void radio_store(void)
{
    if (!radio_dirty || radio_error || !flash_ok || store_lock || plat_usb_recording() ||
        en_playing || en_count_beat || fm1_ms-radio_changed<800u) return;
    if (radio_slot>=16 || forget_pending) {
        if (bti_busy()) return;
        if (st_erase(RADIO_BASE)) {radio_error=1;return;}
        radio_slot=forget_pending=0;
    }
    radio_cfg.crc=st_crc32(&radio_cfg,sizeof radio_cfg-4);
    unsigned at=RADIO_BASE+256*radio_slot;
    radio_record check;
    if (st_prog(at,&radio_cfg,sizeof radio_cfg) || st_read(at,&check,sizeof check) ||
        !record_ok(&check) || check.crc!=radio_cfg.crc) {radio_error=1;return;}
    ++radio_slot;
    radio_dirty=0;
}
