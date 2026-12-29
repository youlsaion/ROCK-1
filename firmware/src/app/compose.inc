/* SPDX-License-Identifier: GPL-3.0-only
 * A single PC arrangement is a bounded list of edits to a factory style.
 * The PC preview and hardware derive the exact same personal record. */
enum { CS_SRC, CS_ROOT, CS_MODE, CS_BPM, CS_KIT, CS_DRUMS, CS_HUMAN,
       CS_BASS, CS_LOW, CS_KEYS, CS_COMP, CS_HIGH, CS_MOTION, CS_TONE,
       CS_LEVEL, CS_SING, CS_SEED, CS_DEG=18, CS_KIND=26, CS_BARS=34, CS_LINE=42, CS_MOVE, CS_GHOST, CS_SWING, CS_SIZE };
static const uint8_t cs_param[] = {P_ROOT,P_MODE,P_TEMPO,P_KIT_KICK,P_PULSE,P_HUMAN,
    P_DR_INST,P_BASS,P_PADTONE,P_PAD_COMP,P_PAD,P_MOTION};

static const uint8_t cs_extra[] = {P_BL_MODE,P_BL_MOVE,P_GHOST,P_SWING};
/* Draft and share-link IDs are independent of the packed storage codes. */
static int draft_bass(int id) { return id == 6 ? 2 : id > 6 ? id-1 : id; }
static int compose_row(const uint8_t *v, song_row_t *r)
{
    int src=v[CS_SRC], g=src/NPIECES, i=src%NPIECES;
    unsigned seed=rd16(v+CS_SEED);
    if (src>=SONG_BASE || !seed || seed>9999 || !v[CS_DEG] ||
        v[CS_TONE]>=VOX_COUNT || v[CS_LEVEL]>100 || v[CS_SING]>1) return 0;
    slot_t *s=&song_slot;
    memset(s,0,sizeof *s);
    en_piece_g(g,i,s->par,&s->pool);
    en_piece_pats_g(g,i,s->pats);
    en_piece_mods_g(g,i,s->mod);
    for (unsigned j=0;j<sizeof cs_param;j++) {
        int p=cs_param[j], value=v[1+j];
        if (p==P_DR_INST) value=draft_bass(value);
        if (value!=clamp_par(p,value)) return 0;
        s->par[p]=value;
    }
    for (unsigned j=0;j<sizeof cs_extra;j++) {
        int p=cs_extra[j], value=v[CS_LINE+j];
        if (value!=clamp_par(p,value)) return 0;
        s->par[p]=value;
    }
    s->par[P_KIT_SNARE]=s->par[P_KIT_HAT]=s->par[P_KIT_PERC]=v[CS_KIT];
    s->pool=EN_MODE_POOL[v[CS_MODE]];
    unsigned types=0;
    for (int j=0;j<8;j++) {
        int d=v[CS_DEG+j], k=v[CS_KIND+j], b=v[CS_BARS+j];
        if (d>(v[CS_MODE]>=MODE_PENT_MAJ?5:7) || k>=EN_NCHORD || b>3) return 0;
        en_prg_put(s->prg,3*j,3,d);
        en_prg_put(s->prg,24+2*j,2,b);
        types|=(unsigned)k<<(3*j);
    }
    s->prg[5]=0x81; /* Loop and a song-local singer. DSP ignores bit 7. */
    for (int j=0;j<3;j++) s->prk[j]=(uint8_t)(types>>(8*j));
    uint8_t *a=s->acl;
    a[0]=0xd7; a[1]=0x51; a[2]=TK_GENERATE; a[3]=v[CS_TONE]; a[4]=v[CS_LEVEL];
    a[5]=75; a[6]=25; a[7]=30; a[8]=25;
    a[9]=15 | ((v[CS_SING]?TK_NORMAL:TK_MUTE)<<4);
    for (int j=0;j<4;j++) wr16(a+10+2*j,1+(seed-1+2017*j)%9999);
    r->source=(uint8_t)(src+1);
    memcpy(r->prg,s->prg,sizeof r->prg);
    memcpy(r->prk,s->prk,sizeof r->prk);
    pack_record(s,r->rec);
    /* Preserve old v1 row checksums. Bridge decodes as Pick on load. */
    if (v[CS_BASS]==6) r->rec[REC_PAR+P_DR_INST]=6;
    return 1;
}

/* Object 125 is a command payload, never a flash object. Version, M number,
 * recipe, 13-byte title, expected bank fingerprint, expected row fingerprint. */
static uint32_t compose_check(const void *data, unsigned len)
{
    const uint8_t *b=data;
    uint32_t h=2166136261u;
    while (len--) h=(h ^ *b++)*16777619u;
    return h;
}
/* Schema 2 carries exactly one personal row. Never accept a bank restore.
 * Packet: schema, destination, update flag, title[13], bank hash, row hash, row. */
static int edit_row_valid(const song_row_t *r)
{
    return r->source && r->source<=SONG_BASE && song_unpack(r,0,1);
}
static int live_diff(const uint8_t *a,const uint8_t *b,int n)
{
    while (n--) if (*a++!=*b++) return 1;
    return 0;
}
static void load_song(int reload);
int ui_create_song(const uint8_t *data, uint32_t len, uint32_t revision)
{
    /* Version 7 only updates the set list. Compare old list and slot
     * ownership before committing. Never replace unrelated global settings. */
    if (len && data[0]==7) {
        if (len!=63 || data[37]>1 || (data[40]&7)>4 || data[40]>20 ||
            rd32(data+59)!=compose_check(data,59)) return 2;
        if (ui_restore_state() || plat_store_locked() || ui.store_wait || manager.queued ||
            ui.song_menu || jr.recording || jr.armed || jr.dirty || plat_usb_recording() ||
            en_playing || en_count_beat || project_pending() || shuffle.active) return 4;
        if (revision!=title_revision || live_diff(data+1,glob.sl,16) || data[17]!=glob.sl_on ||
            live_diff(data+18,glob.wait,2) || data[20]!=glob.dj || live_diff(data+41,song_source,SONG_COUNT)) return 5;
        for (int i=0;i<SL_N;i++) {
            int m=data[21+i]-SONG_BASE;
            if (m>SONG_COUNT || (m>0 && !song_source[m-1])) return 2;
        }
        glob_t next=glob;
        memcpy(next.sl,data+21,16);
        next.sl_on=data[37];
        memcpy(next.wait,data+38,2);
        next.dj=data[40];
        if (plat_store_save(OBJ_GLOB,&next,sizeof next)) return 3;
        glob=next;
        ui.sl_pos=sl_find(); ui.sl_q=0;
        say("SET LIST","SYNCED");
        return 0;
    }
    if (len<3 || !data[1] || data[1]>SONG_COUNT) return 2;
    int ordered=data[0]==5 || data[0]==6, timed=ordered || data[0]==4, chart=timed || data[0]==3, full=chart || data[0]==2, update=full && data[2]==1;
    if (full ? (len!=24+sizeof(song_row_t)+(chart?EN_SECTION_BYTES:0)+(timed?3:0) || data[2]>1) :
        (data[0]!=1 || len!=2+CS_SIZE+NAME_LEN+1+8)) return 2;
    if (ui_restore_state() || plat_store_locked() || ui.store_wait || manager.queued ||
        ui.song_menu || jr.recording || jr.armed || jr.dirty || plat_usb_recording() ||
        en_playing || en_count_beat || project_pending()) return 4;
    int index=data[1]-1, bank=index/SONG_ROWS;
    if (update && active_song==index+1 && song_dirty) return 4;
    const uint8_t *title=data+(full?3:2+CS_SIZE), *checks=title+NAME_LEN+1;
    if (!title[0] || title[NAME_LEN]) return 2;
    for (int j=0;j<NAME_LEN;j++) if (title[j] && (title[j]<32 || title[j]>126)) return 2;
    if (revision!=title_revision || !song_read(bank)) return 5;
    if (update) {
        if (!song_source[index] || data[24]!=song_source[index]) return 5;
    } else if (song_source[index] || take_slot(0,index+1)>=0 || names.title[SONG_BASE+index][0]) return 5;
    if (rd32(checks)!=compose_check(&song_bank,song_bytes(&song_bank))) return 5;
    for (int j=0;j<SONG_ROWS;j++)
        if (song_bank.row[j].source!=song_source[bank*SONG_ROWS+j]) return 5;
    song_row_t *r=&song_bank.row[index%SONG_ROWS];
    if (full) {
        memcpy(r,data+24,sizeof *r);
        if ((data[0]!=6 && (r->rec[1]&240)) || !edit_row_valid(r)) return 2;
        if (ordered && song_slot.cml[0]==0x52 && song_slot.cml[1]==0xb2 && !en_order_size(song_slot.cml)) return 2;
    } else if (!compose_row(data+2,r)) return 2;
    uint8_t *dest=song_bank.charts[index%SONG_ROWS];
    uint8_t *timing=song_bank.lengths[index%SONG_ROWS];
    if (!update) memset(timing,0,3);
    if (chart) {
        if (compose_check(data+24,len-24)!=rd32(checks+4)) return 2;
        memcpy(dest,data+24+sizeof *r,EN_SECTION_BYTES);
        if (timed) {
            const uint8_t *b=data+len-3;
            unsigned codes=b[0]|b[1]<<8|b[2]<<16;
            static const uint8_t max_code[]={5,7,4,4,5,3,4,7};
            for (int i=0;i<PART_END;i++) if (((codes>>(3*i))&7)>max_code[i]) return 2;
            memcpy(timing,b,3);
        }
    } else {
        if (compose_check(r,sizeof *r)!=rd32(checks+4)) return 2;
        if (!update) memset(dest,0,EN_SECTION_BYTES);
    }
    if (plat_store_save(OBJ_SONG_A+bank,&song_bank,song_bytes(&song_bank))) return 3;
    song_source[index]=r->source;
    ui.sig[0]=ui.sig[1]=ui.sig[2]=0;
    int named=set_title(SONG_BASE+index,(const char *)title);
    if (update && active_song==index+1) load_song(1);
    if (!named) return 6;
    say("SONG SAVED",names.title[SONG_BASE+index]);
    return 0;
}
