/* SPDX-License-Identifier: GPL-3.0-only */
/* HYP-1 project. Part of the unity build, after app.h.
 *
 * Ten pieces, each its settings (all but Tune, MIDI out and the theme, which are the player's) and its
 * six drum patterns. While the power is on, each piece keeps its changes as you leave it (proj.slot).
 * The bank is what is saved: one flash object (OBJ_PROJ) holding the pieces saved with Global > SAVE,
 * and the player's three. A flash write silences the audio a moment, so the bank is written while
 * stopped (project_flush, the UI's to call). */
project_t proj;
static uint8_t active_song, song_dirty, pending_song; /* 1-based, zero for a genre piece */

/* THE STORED FORM. Every genre is a bank of ten pieces and has its own flash object (the original's is OBJ_PROJ, the others OBJ_G1 ..): the
 * pieces saved with Global > SAVE, in a packed form (a byte a setting: its value less its lowest, the pool, the six patterns), each in a
 * fixed-size record of IMG_REC bytes, so settings (and, later, a piece's step data) can be added without moving anything: a record
 * written with fewer settings loads with the piece's recipe for the missing ones. A save writes the genre's object (22 ms of silence: the
 * UI fades around it). The player's three (Tune, MIDI out, the theme) are their own small object (OBJ_GLOB). A bank written by an
 * older firmware (the original genre's, 16-bit settings, in OBJ_PROJ) is read as it was and written in this form by the next save. */
#define IMG_MAGIC 0x33505948u                /* "HYP3" */
#define IMG_VER 2u
#define IMG_HDR 16u                          /* magic 4, ver 1, genre 1, npar 2, saved 2, record size 2, 4 spare */
#define IMG_REC 376u
#define IMG_TAIL (IMG_HDR + NPIECES * IMG_REC)   /* after the records: each piece's progression (0.15.6), six bytes; header byte 14 says it is there */
#define IMG_LEN (IMG_TAIL + NPIECES * EN_PRG_LEN)
#define REC_PAR (2u + 2u * EN_NPAT * EN_NLANE)   /* the settings follow the pool and the patterns */
#define REC_MOD (IMG_REC - EN_NLANE * 16u)       /* the step tricks end the record (a record from before them has zeros here) */
#define REC_ACL (REC_MOD - 24u)                  /* the frozen acid line before them (18 bytes; zeros in an older record) */
#define REC_CML1 250u                            /* the frozen pluck line (12 bytes) in the two gaps: six after the settings, six after the acid line */
#define REC_CML2 (REC_ACL + 18u)
#define REC_RECIPE 0xFFu                     /* a setting's byte that says "the piece's recipe" (0.16.3: the pieces page fills a shared piece's newer settings with it; no
                                              * setting spans 255 steps, so pack_slot never writes it) */
typedef char img_fits[IMG_LEN <= PLAT_STORE_MAX ? 1 : -1];
typedef char rec_fits[REC_PAR + P_NPARAMS <= REC_CML1 && REC_CML1 + 6u <= REC_ACL ? 1 : -1];
static uint8_t image[PLAT_STORE_MAX];        /* the playing genre's object, as it is in flash (and as the next save writes it: its first IMG_LEN bytes; the old bank is read here whole first) */
static uint16_t saved;                       /* bit i: piece i is in the image */
static uint8_t pending, pending_glob;        /* the pieces; the player's three (theme, Tune, MIDI out) */
#define SL_N 16                              /* the set list (0.15.21): sixteen pieces in order, kept with the player's three */
typedef struct {
    uint32_t magic;
    int16_t tune, midi, theme;
    uint16_t last_played;                    /* formerly reserved, tagged slot number */
    uint8_t sl[SL_N];                        /* 0 empty, 1..220 factory, 221..238 My Songs */
    uint8_t sl_on, sl_rsv[3];                /* Play: the auto-DJ and PRESETS go through the list */
    uint8_t favorites[(EN_NGENRE*NPIECES+7)/8]; /* indexed by bank and piece, independent of Set list */
    uint8_t voice;                           /* VOX tone + 1, zero inherits the startup piece on upgrade */
    uint8_t wait[2], dj;   /* per-slot start mode, then DJ scope + sound mode in bits 3..4 */
} glob_t;
#define GLOB_FAVORITES 60u
#define GLOB_SETLIST 32u
#define GLOB_MAGIC 0x4C474D50u               /* "PMGL" */
#define GLOB_OLD 12u                         /* the record before the set list (0.15.20 and older): read, the list empty */
_Static_assert(sizeof(glob_t)==64, "Setlist v7 uses the original globals layout");
static glob_t glob;
static int glob_from_old;                    /* the old bank's header had them */
/* THE SLOTS' CHORD TYPES (0.16.6): every genre's pieces' in one object (OBJ_KINDS), as the banks have no byte left; a piece's are its slot's
 * prk while the power is on, and go into this with SAVE like the rest of it. An older object (fewer genres) is read as far as it goes. */
#define KND_MAGIC 0x31444E4Bu               /* "KND1" */
typedef struct { uint32_t magic; uint8_t k[EN_NGENRE][NPIECES][EN_PRK_LEN]; } knd_t;
static knd_t knd;
static uint8_t pending_knd;

#define BANK_MAGIC 0x32505948u               /* "HYP2": the old bank, one object, ten pieces of 16-bit settings */
#define BANK_FORMAT 1u
#define OLD_KIT_MAGIC 0x31505948u            /* "HYP1": the kit before the bank (its theme carried over) */
typedef struct {
    uint32_t magic, format;
    uint16_t pats[EN_NPAT][EN_NLANE];
    int16_t lanes[3 * EN_NLANE];
    uint8_t theme, rsv[15];
} old_kit_t;
#define OLD_KIT_THEME (8 + 2 * EN_NPAT * EN_NLANE + 2 * 3 * EN_NLANE)   /* its theme's byte */

const char *piece_name(int i) { return en_piece_number(i); }

static void recipe(int i, slot_t *s)
{
    en_piece_g(proj.genre, i, s->par, &s->pool);
    en_piece_pats_g(proj.genre, i, s->pats);
    en_piece_mods_g(proj.genre, i, s->mod);
    memset(s->acl, 0, sizeof s->acl);
    memset(s->cml, 0, sizeof s->cml);
    en_piece_prog_g(proj.genre, i, s->prg);
    memset(s->prk, 0, sizeof s->prk);
}

/* Older banks used 24 synth bass slots. Keep their songs readable. */
static int bass_slot(int p, int v)
{
    static const uint8_t replacement[] = {7,1,4,3,0,5,2,6,4,2,0,6,5,7,3,1};
    /* Stored codes 8..23 belong to old synths. New strings use 24 and 25. */
    if (p == P_DR_INST && (v == 24 || v == 25)) return v - 16;
    return p == P_DR_INST && v >= 8 && v < 24 ? replacement[v - 8] : v;
}

static int16_t clamp_par(int p, int v)
{
    const en_param_t *pi = en_param_info(p);
    return (int16_t)(v < pi->lo ? pi->lo : v > pi->hi ? pi->hi : v);
}

static int pool_ok(uint32_t p)               /* the root and at least two more notes */
{
    int n = 0, i;
    for (i = 0; i < 12; i++)
        n += (int)(p >> i & 1u);
    return (p & 1u) && !(p >> 12) && n >= 3;
}

/* The retired acid recorder has 18 bytes per slot. Tagged, range checked
 * and never passed to the acid decoder. The HYP3 offsets stay unchanged. */
static uint16_t take_controls[TK_N];
static int take_limit(int i)
{
    return i >= TK_ID ? 9999 : i >= TK_LOCK ? 1 :
           i == TK_TONE ? VOX_COUNT-1 : i == TK_MODE || i == TK_MIX ? 2 : 100;
}
static void take_read(const uint8_t *b)
{
    static const uint16_t defaults[TK_N] = {TK_GENERATE,VOX_MALE,57,TK_NORMAL,75,25,30,25};
    int ok = b[0] == 0xD7 && b[1] == 0x51 && b[9] < 48;
    for (int j = 0; j < 8; j++) {
        take_controls[j] = j < 3 ? b[2+j] : j == 3 ? b[9] >> 4 : b[1+j];
        if (take_controls[j] > take_limit(j)) ok = 0;
    }
    for (int j = 0; j < 4; j++) {
        take_controls[TK_LOCK+j] = b[9] >> j & 1;
        take_controls[TK_ID+j] = b[10+2*j] | b[11+2*j] << 8;
        if (take_controls[TK_ID+j] > 9999) ok = 0;
    }
    if (!ok) memcpy(take_controls,defaults,sizeof defaults);
}
static void take_write(uint8_t *b, int saving)
{
    b[0] = 0xD7; b[1] = 0x51;
    for (int j = 0; j < 3; j++) b[2+j] = (uint8_t)take_controls[j];
    b[9] = (uint8_t)(take_controls[TK_MIX] << 4);
    for (int j = 0; j < 4; j++) {
        int hold = saving || take_controls[TK_LOCK+j] || !take_controls[TK_VAR+j] ||
                   (!j && take_controls[TK_MODE] == TK_SESSION);
        uint16_t id = hold ? en_take_id[j] : 0;
        b[5+j] = (uint8_t)take_controls[TK_VAR+j];
        b[9] |= (uint8_t)(take_controls[TK_LOCK+j] << j);
        b[10+2*j] = (uint8_t)id;
        b[11+2*j] = (uint8_t)(id >> 8);
    }
}

static void take_from(const slot_t *s)
{
    int p, l;
    for (p = 0; p < P_NPARAMS; p++)
        if (!en_par_sticky(p))
            proj.par[p] = s->par[p];
    proj.par[P_ACID] = proj.par[P_CM_LVL] = 0;
    proj.pool = s->pool;
    for (p = 0; p < EN_NPAT; p++)
        for (l = 0; l < EN_NLANE; l++)
            en_pats[p][l] = s->pats[p][l];
    for (l = 0; l < EN_NLANE; l++)
        for (p = 0; p < 16; p++)
            en_mod[l][p] = s->mod[l][p];
    take_read(s->acl);
    proj.par[P_AC_LOCK] = proj.par[P_CM_LOCK] = 0;
    memset(proj.acl, 0, sizeof proj.acl);
    memcpy(proj.cml, s->cml, sizeof proj.cml);
    memcpy(proj.prg, s->prg, sizeof proj.prg);
    memcpy(proj.prk, s->prk, sizeof proj.prk);
}

static void take(int i) { take_from(&proj.slot[i]); }

static void capture_slot(slot_t *s, int saving)
{
    int p, l;
    for (p = 0; p < P_NPARAMS; p++)
        s->par[p] = proj.par[p];
    s->pool = proj.pool;
    for (p = 0; p < EN_NPAT; p++)
        for (l = 0; l < EN_NLANE; l++)
            s->pats[p][l] = en_pats[p][l];
    for (l = 0; l < EN_NLANE; l++)
        for (p = 0; p < 16; p++)
            s->mod[l][p] = en_mod[l][p];
    take_write(s->acl,saving || project_saved(proj.piece));
    if (active_song && en_order_size(proj.cml)) memcpy(s->cml,proj.cml,sizeof s->cml);
    else if (proj.par[P_CM_LOCK]) en_pluck_pack(s->cml);
    memcpy(s->prg, proj.prg, sizeof s->prg);
    memcpy(s->prk, proj.prk, sizeof s->prk);
}

static uint16_t rd16(const uint8_t *b) { return (uint16_t)(b[0] | b[1] << 8); }
static uint32_t rd32(const uint8_t *b) { return (uint32_t)rd16(b) | (uint32_t)rd16(b + 2) << 16; }
static void wr16(uint8_t *b, uint32_t v) { b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); }
static void wr32(uint8_t *b, uint32_t v) { wr16(b, v); wr16(b + 2, v >> 16); }
static uint32_t obj_of(int g) { return g <= 0 ? (uint32_t)OBJ_PROJ : g <= 18 ? (uint32_t)OBJ_G1 + (uint32_t)g - 1u : (uint32_t)OBJ_G19 + (uint32_t)g - 19u; }   /* (genres 19 on: after the MIDI map's, 2026-11-15) */

static void glob_sync(void)                  /* the player's three, from play */
{
    glob.tune = proj.par[P_TUNE];
    glob.midi = proj.par[P_MIDI];
    glob.theme = proj.par[P_THEME];
}

/* a piece in the stored form, and back (the slot should hold the recipe first: what the record lacks keeps it). 1: a good piece */
static void keep(int saving)
{
    if (!active_song) capture_slot(&proj.slot[proj.piece], saving);
}

static void pack_record(const slot_t *s, uint8_t *rec)
{
    int p, l;
    memset(rec, 0, IMG_REC);
    wr16(rec, s->pool);
    for (p = 0; p < EN_NPAT; p++)
        for (l = 0; l < EN_NLANE; l++)
            wr16(rec + 2 + 2 * (p * EN_NLANE + l), s->pats[p][l]);
    for (p = 0; p < P_NPARAMS; p++) {
        int v = s->par[p] - en_param_info(p)->lo;
        if (p == P_DR_INST && v >= 8) v += 16;
        rec[REC_PAR + p] = (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v);
    }
    for (l = 0; l < EN_NLANE; l++)
        for (p = 0; p < 16; p++)
            rec[REC_MOD + l * 16 + p] = s->mod[l][p];
    memcpy(rec + REC_ACL, s->acl, 18);
    memcpy(rec + REC_CML1, s->cml, 6);
    memcpy(rec + REC_CML2, s->cml + 6, 6);
}
static void pack_slot(const slot_t *s, int i)
{
    uint8_t *rec = image + IMG_HDR + (uint32_t)i * IMG_REC;
    int p;
    memcpy(image + IMG_TAIL + (uint32_t)i * EN_PRG_LEN, s->prg, EN_PRG_LEN);
    for (p = 0; p < EN_PRK_LEN; p++)          /* (a changed type: the object goes with the next write; no memcmp in the emulator's libc) */
        if (knd.k[proj.genre][i][p] != s->prk[p]) {
            knd.k[proj.genre][i][p] = s->prk[p];
            pending_knd = 1;
        }
    pack_record(s, rec);
}

static int unpack_record(const uint8_t *rec, uint32_t npar, slot_t *s)
{
    int p, l, bad = 0;
    for (p = 0; p < EN_NPAT; p++)
        for (l = 0; l < EN_NLANE; l++)
            s->pats[p][l] = rd16(rec + 2 + 2 * (p * EN_NLANE + l));
    s->pool = rd16(rec);
    for (l = 0; l < EN_NLANE; l++)
        for (p = 0; p < 16; p++)
            s->mod[l][p] = rec[REC_MOD + l * 16 + p];
    memcpy(s->acl, rec + REC_ACL, 18);
    memcpy(s->cml, rec + REC_CML1, 6);
    memcpy(s->cml + 6, rec + REC_CML2, 6);
    for (p = 0; (uint32_t)p < npar && p < P_NPARAMS; p++) {
        const int v = bass_slot(p, en_param_info(p)->lo + rec[REC_PAR + p]);
        if (rec[REC_PAR + p] == REC_RECIPE)      /* a shared piece made before this setting existed (web/pieces): the recipe's, as an older bank's missing ones */
            continue;
        if (p == P_AC_CHANCE && v > 1) {         /* (a development build kept a chance here, 100: now the sync, bars) */
            s->par[p] = 0;
            continue;
        }
        bad |= v > en_param_info(p)->hi;
        s->par[p] = clamp_par(p, v);
    }
    return !bad && pool_ok(s->pool);
}
static int unpack_slot(int i, uint32_t npar, int tail, slot_t *s)   /* tail: the image has the progressions */
{
    const uint8_t *rec = image + IMG_HDR + (uint32_t)i * IMG_REC;
    if (tail)
        memcpy(s->prg, image + IMG_TAIL + (uint32_t)i * EN_PRG_LEN, EN_PRG_LEN);
    else
        memset(s->prg, 0, EN_PRG_LEN);
    memcpy(s->prk, knd.k[proj.genre][i], EN_PRK_LEN);
    return unpack_record(rec, npar, s);
}

static void pluck_old(slot_t *s)               /* a piece stored when twenty-two DX voices were built in: the player's own voices (34 on) are now eight places up */
{
    if (s->par[P_CM_SND] >= 12 + 22)
        s->par[P_CM_SND] = (int16_t)(s->par[P_CM_SND] + (EN_NFMFACT - 22));
}
static void ans_old(slot_t *s)                /* the acid answer in the development builds before 0.6.0: 1 octave up, 2 fifth up, 3 mirror, 4 sparse, 5 octave down, 6 fifth down; and the old style's place (now its sync: bars) */
{
    static const uint8_t M[7] = {0, 8, 13, 22, 37, 6, 11};   /* kind * 5 + direction (3 up, 1 down, 2 the same) */
    const int v = s->par[P_AC_RESP];
    s->par[P_AC_RESP] = (int16_t)(v >= 0 && v < 7 ? M[v] : 0);
    s->par[P_AC_CHANCE] = 0;
}
static void image_header(int g)
{
    memset(image, 0, IMG_HDR);
    wr32(image, IMG_MAGIC);
    image[4] = IMG_VER;
    image[5] = (uint8_t)g;
    wr16(image + 6, P_NPARAMS);
    wr16(image + 8, saved);
    wr16(image + 10, IMG_REC);
    image[12] = 1;                           /* 1: the acid answer in its present form (kind * 5 + direction) */
    image[13] = 1;                           /* 1: the pluck's sounds numbered with thirty built-in DX voices (0: twenty-two, the player's own voices from 34, not 42) */
    image[14] = 1;                           /* 1: the progressions follow the records (0.15.6; an older image ends with the records) */
}

/* the old bank (OBJ_PROJ, 16-bit settings): its pieces into the slots, as before: read field by field, so a bank written with fewer
 * settings still loads; the settings it lacks take their defaults. n: its length, in image. */
static void old_bank_load(int n)
{
    const uint32_t HDR = 20u;
    int i, p, l;
    uint32_t npar, stride;
    int old_rate, old_theme, old_tone;
    const uint8_t *raw = image;
    old_tone = n >= (int)HDR && rd16(raw + 18) < 3;                    /* P_AC_EVERY was the old unused tone (50) */
    old_theme = n >= (int)HDR && rd16(raw + 18) < 2;                 /* the themes were in the order Synth, Acid, Ice, Ember, Phosphor, Imp */
    old_rate = n >= (int)HDR && rd16(raw + 18) == 0;   /* a bank from before the pluck's Rate was sorted slow to fast: 1/8, 1/16, 1/4, 3/16 */
    npar = n >= (int)HDR ? rd16(raw + 8) : 0u;
    stride = npar * 2u + 2u + 2u * EN_NPAT * EN_NLANE;
    if (n >= (int)HDR && rd32(raw) == BANK_MAGIC && rd32(raw + 4) == BANK_FORMAT && npar >= 1u && npar <= P_NPARAMS &&
        (uint32_t)n >= HDR + NPIECES * stride) {
        uint16_t sv = rd16(raw + 10);
        glob.tune = (int16_t)rd16(raw + 12);
        glob.midi = (int16_t)rd16(raw + 14);
        glob.theme = (int16_t)rd16(raw + 16);
        glob_from_old = 1;
        if (old_theme)
            glob.theme = (int16_t)(glob.theme >= 5 ? 0 : glob.theme + 1);   /* (Imp is the first now, the others one on) */
        for (i = 0; i < NPIECES; i++) {
            const uint8_t *q = raw + HDR + (uint32_t)i * stride;
            slot_t *s = &proj.slot[i];
            int bad = 0;
            if (!(sv >> i & 1u))
                continue;
            for (p = 0; p < P_NPARAMS; p++) {
                int v = (uint32_t)p < npar ? (int16_t)rd16(q + 2 * p) : en_param_info(p)->def;
                v = bass_slot(p, v);
                if (p == P_AC_EVERY && old_tone)
                    v = 0;
                if (p == P_CM_RATE && old_rate)
                    v = (v + 2) & 3;      /* (old 0 1 2 3 = 1/8 1/16 1/4 3/16 is now 2 3 0 1) */
                bad |= p != P_STYLE && v != clamp_par(p, v);   /* (the old style is converted below) */
                s->par[p] = (int16_t)v;
            }
            en_style_sounds(s->par);         /* stored with a style (before 1.0.27): its sounds and kit */
            ans_old(s);
            pluck_old(s);
            q += 2u * npar;
            s->pool = rd16(q);
            q += 2;
            for (p = 0; p < EN_NPAT; p++)
                for (l = 0; l < EN_NLANE; l++)
                    s->pats[p][l] = rd16(q + 2 * (p * EN_NLANE + l));
            if (bad || !pool_ok(s->pool))
                sv &= (uint16_t)~(1u << i);   /* out of range: not saved */
        }
        saved = sv;
    } else if (n >= (int)sizeof(old_kit_t) && rd32(raw) == OLD_KIT_MAGIC) {
        glob.theme = clamp_par(P_THEME, raw[OLD_KIT_THEME]);
        glob_from_old = 1;
    }
}

/* genre g's pieces (proj.genre is g): each its recipe, or as saved. The original genre may still have the old form in flash: read it,
 * and make the image from it (flash is left as it is until the next save). */
static void image_load(int g)
{
    int i, n;
    saved = 0;
    for (i = 0; i < NPIECES; i++)
        recipe(i, &proj.slot[i]);
    n = plat_store_load(obj_of(g), image, sizeof image);
    if (n >= (int)IMG_HDR && rd32(image) == IMG_MAGIC && image[4] == IMG_VER && image[5] == (uint8_t)g && rd16(image + 10) == IMG_REC &&
        (uint32_t)n >= IMG_TAIL) {
        const int tail = image[14] == 1 && (uint32_t)n >= IMG_LEN;
        const uint32_t npar = rd16(image + 6);
        const uint16_t sv = rd16(image + 8);
        const int enc = image[12];
        for (i = 0; i < NPIECES; i++)
            if (sv >> i & 1u) {
                if (unpack_slot(i, npar, tail, &proj.slot[i])) {
                    saved |= (uint16_t)(1u << i);
                    if (!enc)
                        ans_old(&proj.slot[i]);
                    if (!image[13])
                        pluck_old(&proj.slot[i]);
                } else {
                    recipe(i, &proj.slot[i]);       /* out of range: not saved */
                }
            }
    } else {
        if (g == 0 && n > 0)
            old_bank_load(n);
        memset(image, 0, sizeof image);
    }
    memset(image + IMG_TAIL, 0, NPIECES * EN_PRG_LEN);
    for (i = 0; i < NPIECES; i++)       /* the image is what the slots saved hold */
        if (saved >> i & 1u)
            pack_slot(&proj.slot[i], i);
    image_header(g);
}

static void knd_load(void)                   /* the slots' chord types: as far as the object goes (none: every slot the piece's) */
{
    int n;
    memset(&knd, 0, sizeof knd);
    n = plat_store_load(OBJ_KINDS, &knd, sizeof knd);   /* (read in place: what an older, shorter object lacks stays 0) */
    if (n < 4 || knd.magic != KND_MAGIC)
        memset(&knd, 0, sizeof knd);
    knd.magic = KND_MAGIC;
}

static void glob_load(void)                  /* the player's three: their object, else the old bank's header, else the defaults */
{
    glob_t g;
    memset(&g, 0, sizeof g);
    const int n = plat_store_load(OBJ_GLOB, &g, sizeof g);
    if ((n == (int)sizeof g || n == GLOB_FAVORITES || n == GLOB_SETLIST || n == (int)GLOB_OLD) && g.magic == GLOB_MAGIC) {
        glob = g;
    } else if (!glob_from_old) {
        glob.tune = en_param_info(P_TUNE)->def;
        glob.midi = en_param_info(P_MIDI)->def;
        glob.theme = en_param_info(P_THEME)->def;
    }
    glob.magic = GLOB_MAGIC;
}

/* Two independently journaled objects, 0xC9000..0xCCFFF. Keep the genre
 * image in RAM untouched while auditioning or saving a personal copy. */
enum { SONG_ROWS = 9, SONG_COUNT = 2 * SONG_ROWS, SONG_BASE = EN_NGENRE * NPIECES };
typedef struct {
    uint8_t source, prg[EN_PRG_LEN], prk[EN_PRK_LEN], rec[IMG_REC];
} song_row_t;
typedef struct {
    uint8_t header[8];
    song_row_t row[SONG_ROWS];
    uint8_t charts[SONG_ROWS][EN_SECTION_BYTES];
    uint8_t lengths[SONG_ROWS][3];
} song_bank_t;
#define SONG_ORIGINAL (8u+SONG_ROWS*sizeof(song_row_t))
#define SONG_CHARTS (SONG_ORIGINAL+SONG_ROWS*EN_SECTION_BYTES)
static uint8_t current_lengths[3];
static uint8_t current_chart[EN_SECTION_BYTES];
static unsigned song_bytes(const song_bank_t *b) {
    for (int j=0;j<SONG_ROWS;j++) for (int i=0;i<3;i++)
        if (b->lengths[j][i]) return sizeof *b;
    for (int j=0;j<SONG_ROWS;j++) for (int i=0;i<EN_SECTION_BYTES;i++)
        if (b->charts[j][i]) return SONG_CHARTS;
    return SONG_ORIGINAL;
}
_Static_assert(sizeof(song_bank_t) <= PLAT_STORE_MAX && SONG_BASE + SONG_COUNT <= 255, "song bank size");
static song_bank_t song_bank __attribute__((section(".pool.bk")));
static slot_t song_slot __attribute__((section(".pool.bk")));
static uint8_t song_source[SONG_COUNT];
#define SONG_MAGIC 0x31474E53u /* SNG1 */

static int song_valid(int bank, const uint8_t *b, uint32_t n)
{
    if ((n != sizeof(song_bank_t) && n != SONG_CHARTS && n != SONG_ORIGINAL) || rd32(b) != SONG_MAGIC || b[4] != bank ||
        rd16(b+6) != P_NPARAMS) return 0;
    for (int j=0; j<SONG_ROWS; j++)
        if (b[8+j*sizeof(song_row_t)] > SONG_BASE) return 0;
    return 1;
}

static int song_read(int bank)
{
    int n = plat_store_load(OBJ_SONG_A + bank, &song_bank, sizeof song_bank);
    if (n == SONG_ORIGINAL || n==SONG_CHARTS) memset(song_bank.lengths,0,sizeof song_bank.lengths);
    if (n == SONG_ORIGINAL) memset(song_bank.charts,0,sizeof song_bank.charts);
    if (n > 0) return song_valid(bank, song_bank.header, n);
    memset(&song_bank, 0, sizeof song_bank);
    wr32(song_bank.header, SONG_MAGIC);
    song_bank.header[4] = (uint8_t)bank;
    wr16(song_bank.header+6, P_NPARAMS);
    return 1;
}

/* Personal songs only. Tag the unused high nibble of the 12-bit pool.
 * Freeze the parameter widths for this format. Never truncate a parameter
 * or expand the 3833-byte bank. Unmarked rows remain byte compatible. */
static uint8_t current_variants[EN_VAR_BYTES];
static int variant_io(uint8_t *rec,uint8_t *v,int write)
{
    static const uint8_t widths[]={
        7,7,7,7,7,7,7,7,7,7,5,7,7,7,7,7,
        4,7,3,3,3,3,7,3,7,7,3,7,7,7,4,7,
        3,3,7,7,7,7,7,7,5,7,4,2,7,3,7,7,
        3,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
        7,7,7,7,3,7,7,4,3,7,1,3,1,1,7,7,
        7,1,3,3,4,5,5,5,5,1,1,1,3,1,2,3,
        3,2,7,6,7,3,7,4,2,2,7,7,7,7,7,7,
        7,7,7,7,7,7,7,7,7,7,1,2,7,7,7,7,
        3,7,7,7,4,4,4,4,4,4,7,7,7,7,7,7,
        3,3,3,3,3,3,3,6,5,7,7,7,7,2,7,2,
        4,7,7,7,4,4,2,3,3,3,3,3,3,1,7,1,
    };
    int j=0;
    if (write) {
        int i=0;
        while (i<EN_VAR_BYTES && !v[i]) ++i;
        if (i==EN_VAR_BYTES) return 1;
        if (rec[1]&240) return 0;
        rec[1]|=160;
    } else {
        memset(v,0,EN_VAR_BYTES);
        if (!(rec[1]&240)) return 1;
        if ((rec[1]&240)!=160) return 0;
        rec[1]&=15;
    }
    for (unsigned p=0;p<sizeof widths;p++) {
        uint8_t *b=rec+REC_PAR+p;
        for (int k=p==P_DR_INST?7:widths[p];k<8 && j<8*EN_VAR_BYTES;k++,j++) {
            unsigned mask=1u<<k, bit=1u<<(j%8);
            if (write) {
                if (*b&mask) return 0;
                if (v[j/8]&bit) *b|=mask;
            } else if (*b&mask) {
                v[j/8]|=bit;
                *b&=~mask;
            }
        }
    }
    if (j!=8*EN_VAR_BYTES) return 0;
    for (int i=0;i<24;i++) {
        int x=(v[i/2]>>(4*(i%2)))&15;
        if (x>6 && x<10) return 0;
    }
    unsigned seen=0;
    for (int i=12;i<EN_VAR_BYTES && v[i];) {
        int id=v[i++];
        if (id>24 || (seen&(1u<<id)) || i==EN_VAR_BYTES) return 0;
        seen|=1u<<id;
        int n=v[i++];
        if (!n || n>16 || i+n>EN_VAR_BYTES || !(v[i]&7)) return 0;
        i+=n;
    }
    return 1;
}
static int song_unpack(const song_row_t *r,uint8_t *variants,int strict)
{
    uint8_t rec[IMG_REC], v[EN_VAR_BYTES];
    memcpy(rec,r->rec,IMG_REC);
    if (!variant_io(rec,v,0)) return 0;
    if (strict) for (int p=0;p<P_NPARAMS;p++) if (rec[REC_PAR+p]==REC_RECIPE) return 0;
    if (!unpack_record(rec,P_NPARAMS,&song_slot)) return 0;
    if (variants) memcpy(variants,v,sizeof v);
    return 1;
}

static int song_decode(int index)
{
    if (pending_song || !song_source[index] || !song_read(index / SONG_ROWS)) return 0;
    const song_row_t *r = &song_bank.row[index % SONG_ROWS];
    if (r->source != song_source[index]) return 0;
    memset(&song_slot, 0, sizeof song_slot);
    memcpy(song_slot.prg, r->prg, EN_PRG_LEN);
    memcpy(song_slot.prk, r->prk, EN_PRK_LEN);
    if (!song_unpack(r,current_variants,0)) return 0;
    memcpy(current_lengths,song_bank.lengths[index%SONG_ROWS],3);
    memcpy(current_chart,song_bank.charts[index%SONG_ROWS],sizeof current_chart);
    return 1;
}

static void restore_original(void)
{
    int i = proj.piece;
    recipe(i, &proj.slot[i]);
    if (project_saved(i)) unpack_slot(i, P_NPARAMS, 1, &proj.slot[i]);
    proj.edited &= (uint16_t)~(1u << i);
}

static int song_stage(int index)
{
    if (pending_song || !song_read(index / SONG_ROWS)) return 0;
    song_row_t *r = &song_bank.row[index % SONG_ROWS];
    for (int j=0; j<SONG_ROWS; j++)
        if (song_bank.row[j].source != song_source[index / SONG_ROWS * SONG_ROWS + j]) return 0;
    memset(&song_slot, 0, sizeof song_slot);
    capture_slot(&song_slot, 1);
    r->source = (uint8_t)(1 + proj.genre * NPIECES + proj.piece);
    memcpy(r->prg, song_slot.prg, EN_PRG_LEN);
    memcpy(r->prk, song_slot.prk, EN_PRK_LEN);
    pack_record(&song_slot, r->rec);
    if (active_song && !variant_io(r->rec,current_variants,1)) return 0;
    if (!active_song) memset(current_lengths,0,3);
    memcpy(song_bank.lengths[index%SONG_ROWS],current_lengths,3);
    if (active_song) memcpy(song_bank.charts[index%SONG_ROWS],current_chart,sizeof current_chart);
    else {
        memset(song_bank.charts[index%SONG_ROWS],0,sizeof current_chart);
        memset(current_chart,0,sizeof current_chart);
    }
    pending_song = (uint8_t)(index+1);
    return 1;
}

static int song_commit(void)
{
    int index = pending_song-1;
    if (plat_store_save(OBJ_SONG_A + index/SONG_ROWS, &song_bank, song_bytes(&song_bank))) return -1;
    song_source[index] = song_bank.row[index%SONG_ROWS].source;
    pending_song = 0;
    return 0;
}

static int current_dirty(void)
{
    return active_song ? song_dirty || pending_song : (proj.edited >> proj.piece & 1u) || pending || pending_knd;
}
static int current_saved(void) { return active_song || project_saved(proj.piece); }

#define LAST_PLAYED_TAG 0x5200u
static void remember_played(void)
{
    const uint16_t slot = LAST_PLAYED_TAG + (active_song ? SONG_BASE + active_song - 1 : proj.genre * NPIECES + proj.piece);
    if (glob.last_played != slot) {
        glob.last_played = slot;
        pending_glob = 1;
    }
}

/* Restore the slot, never the transport or unsaved edits. */
void project_start(uint32_t seed)
{
    uint32_t i;
    memset(&proj, 0, sizeof proj);
    memset(&glob, 0, sizeof glob);
    glob_from_old = pending_glob = 0;
    knd_load();
    image_load(0);                         /* import global settings from legacy bank headers */
    glob_load();
    unsigned slot = glob.last_played - LAST_PLAYED_TAG;
    active_song = song_dirty = pending_song = 0;
    memset(song_source, 0, sizeof song_source);
    for (int b=0; b<2; b++)
        if (song_read(b))
            for (int j=0; j<SONG_ROWS; j++)
                song_source[b*SONG_ROWS+j] = song_bank.row[j].source;
    /* Discard dangling M references before a free slot can be reused. */
    for (unsigned j=0;j<SL_N;j++) {
        unsigned id=glob.sl[j]-1u;
        if (glob.sl[j] && id>=SONG_BASE && (id>=SONG_BASE+SONG_COUNT || !song_source[id-SONG_BASE])) {
            glob.sl[j]=0;
            glob.wait[j/8]&=~(1u<<(j%8));
            pending_glob=1;
        }
    }
    if ((glob.dj&7)>4 || glob.dj>20) glob.dj=0;
    if (slot >= SONG_BASE && slot < SONG_BASE + SONG_COUNT && song_decode(slot - SONG_BASE)) {
        active_song = (uint8_t)(slot - SONG_BASE + 1);
        slot = song_source[active_song-1] - 1;
    }
    if (slot >= EN_NGENRE * NPIECES)
        slot = EN_GENRE_PSYROCK * NPIECES;
    proj.genre = (uint8_t)(slot / NPIECES);
    if (proj.genre) image_load(proj.genre);
    en_genre(proj.genre);
    for (i = 0; i < P_NPARAMS; i++)
        proj.par[i] = en_param_info((int)i)->def;
    proj.par[P_TUNE] = clamp_par(P_TUNE, glob.tune);
    proj.par[P_MIDI] = clamp_par(P_MIDI, glob.midi);
    proj.par[P_THEME] = clamp_par(P_THEME, glob.theme);
    proj.leds = 1;
    proj.piece = (uint8_t)(slot % NPIECES);
    if (active_song) take_from(&song_slot);
    else take(proj.piece);
    /* A pre-voice record starts with its saved singer. No flash write on
     * boot: the next global change will carry this value forward. */
    const unsigned first_voice = seed >> 31 ? VOX_FEMALE : VOX_MALE;
    if (active_song && (proj.prg[5] & 128)) { /* PC song carries its own singer */
        if (!glob.voice || glob.voice>VOX_COUNT) glob.voice=first_voice+1;
    } else if (glob.voice && glob.voice <= VOX_COUNT)
        take_controls[TK_TONE] = glob.voice - 1;
    else {
        if (!active_song && !project_saved(proj.piece))
            take_controls[TK_TONE] = first_voice;
        glob.voice = (uint8_t)(take_controls[TK_TONE] + 1);
    }
    if (seed)
        en_seed(seed ^ seed >> 16);
}

void project_apply(void)
{
    en_variants(active_song?current_variants:0);
    en_order(active_song?proj.cml:0);
    en_lengths(active_song?current_lengths:0);
    en_sections(active_song?current_chart:0);
    en_load_params(proj.par);
    en_take_load(take_controls);
    en_pool(proj.pool);
    if (proj.par[P_AC_LOCK]) {               /* a frozen acid line: the piece's own (never an empty one: that is a line never stored) */
        int k, any = 0;
        for (k = 0; k < 18; k++)
            any |= proj.acl[k];
        if (any)
            en_acid_unpack(proj.acl);
    }
    if (proj.par[P_CM_LOCK]) {               /* a frozen pluck line, likewise */
        int k, any = 0;
        for (k = 0; k < 12; k++)
            any |= proj.cml[k];
        if (any)
            en_pluck_unpack(proj.cml);
    }
    en_prog(proj.prg);
    en_prog_kinds(proj.prk);
    en_piece_slot(proj.piece);
    en_trim(proj.genre, proj.piece);
    if (!en_playing && en_song_pick == SONG_FULL) en_song_mode(1); /* reset the stopped preview to Intro */
}

/* Keep the live singer across navigation, including favorites and the
 * set list, and when restoring the factory settings of a single piece. */
static void take_with_current_voice(void)
{
    const uint16_t tone = (proj.prg[5]&128) && glob.voice ? glob.voice-1 : take_controls[TK_TONE];
    take(proj.piece);
    take_controls[TK_TONE] = tone;
}

void project_piece(int i)
{
    keep(0);
    active_song = song_dirty = 0;
    proj.piece = (uint8_t)((i % NPIECES + NPIECES) % NPIECES);
    take_with_current_voice();
}

/* the genres: each is its own object in flash (the pieces saved in it, the rest its recipes). A switch brings up the other bank with the
 * same piece number; the changes not saved last while you stay in a genre. (0.15.20: the original genre is like the others: its unsaved
 * changes no longer wait for it while you are in another, which freed 5.5 KB of the tight RAM.) */
void project_set_genre(int g)
{
    g = ((g % EN_NGENRE) + EN_NGENRE) % EN_NGENRE;
    if (g == proj.genre)
        return;
    keep(0);
    active_song = song_dirty = 0;
    if (pending)
        project_flush();                     /* (a piece saved but not yet written goes first) */
    proj.genre = (uint8_t)g;
    image_load(g);
    proj.edited = 0;
    take_with_current_voice();
}

void project_piece_save(void)
{
    if (active_song) return;
    keep(1);
    pack_slot(&proj.slot[proj.piece], proj.piece);
    saved |= (uint16_t)(1u << proj.piece);
    proj.edited &= (uint16_t)~(1u << proj.piece);
    pending = 1;
}

void project_piece_factory(void)
{
    if (active_song) return;
    recipe(proj.piece, &proj.slot[proj.piece]);
    take_with_current_voice();
    if (saved >> proj.piece & 1u) {
        saved &= (uint16_t)~(1u << proj.piece);
        memset(image + IMG_HDR + (uint32_t)proj.piece * IMG_REC, 0, IMG_REC);
        memset(image + IMG_TAIL + (uint32_t)proj.piece * EN_PRG_LEN, 0, EN_PRG_LEN);
        memset(knd.k[proj.genre][proj.piece], 0, EN_PRK_LEN);
        pending_knd = 1;
        pending = 1;
    }
    proj.edited &= (uint16_t)~(1u << proj.piece);
}

void project_globals(void)
{
    glob_sync();
    pending_glob = 1;
}

int project_saved(int i) { return (unsigned)i < NPIECES && (saved >> i & 1u); }
int project_usb_audio(void) { return glob.sl_rsv[2] % 5u; }   /* (0.16.25: the global record's third spare byte) */
int project_pending(void) { return pending_song || pending || pending_glob || pending_knd; }
int project_pending_globals(void) { return pending_glob; }

int project_flush(void)
{
    if (pending_song && song_commit()) return -1;
    if (!pending && !pending_glob && !pending_knd)
        return 0;
    if (pending) {
        image_header(proj.genre);
        if (plat_store_save(obj_of(proj.genre), image, IMG_LEN) != 0)
            return -1;
        pending = 0;
    }
    if (pending_knd) {
        knd.magic = KND_MAGIC;
        if (plat_store_save(OBJ_KINDS, &knd, sizeof knd) != 0)
            return -1;
        pending_knd = 0;
    }
    return project_flush_globals();
}

/* the player's three alone, into flash as they are (a piece saved but not yet written stays waiting):
 * the music plays from power-on, so these are written without waiting for it to stop */
int project_flush_globals(void)
{
    if (!pending_glob)
        return 0;
    glob.magic = GLOB_MAGIC;
    if (plat_store_save(OBJ_GLOB, &glob, sizeof glob) != 0)
        return -1;
    pending_glob = 0;
    return 0;
}
