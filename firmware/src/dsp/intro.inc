/* SPDX-License-Identifier: GPL-3.0-only */
/* A row follows ROCK_TITLES in slot order. Five cues per piece, no RNG.
 * Lead: Keys, Bass, Drums, Toms, Layered duet, unison hits (X),
 * Groove, or rhythm Pair. Pulse A..P is the band accent grid.
 * Keys: Wash, Echo, Riff, Chord, Stabs, Unison or Arpeggio.
 * Bass: Pedal, Fifth, Octave or Walk. Exit: Fill, Pause or Run.
 * Nothing is serialized: the harmony, form and user drum lanes stay editable. */
static const char intro_score[EN_NGENRE][EN_NPIECES][5] = {
    {"GDCFF","LGROR","BDSWF","TJSFR","KBCOP","XAUFP","GFAOF","PHSWF","DEUPR","XIROR"}, /* CLASSIC */
    {"GJSWF","BJRWF","TKWFF","LJSPP","PGSWR","KLEWF","XJUWF","KBCFP","DKSWR","BGRWF"}, /* BLUES */
    {"XERPF","PGUOR","DHRPR","TDUFF","BIRPF","XGRPR","GECOR","TLRFF","BHROR","XFUFP"}, /* HARD */
    {"DPRPR","PHROR","GLSPF","XCUFP","THUOR","BERPF","XHUPR","DFRFF","PHCOR","XERPR"}, /* PUNK */
    {"TBWPP","LDROF","BAWPP","XIRPR","PDRFF","DEROP","KBEFP","TKRPF","LGWOR","XFUOP"}, /* GRUNGE */
    {"BERFF","KBEOP","LIROR","GDSFF","PJRFR","KIAOR","KEWFP","TDSOR","LBWPP","GCAFF"}, /* INDIE */
    {"KDWOR","XIRFP","PIROR","KFEFF","BDRPR","LAEPP","THUOF","XLRFR","KMEOP","PFRPR"}, /* ALT */
    {"DGRPF","XHUFR","BDROR","XIRPP","PHRPR","TEUOF","KPCFP","DEROR","GFSFF","THUPR"}, /* GARAGE */
    {"THRFF","GGROR","LFAFP","PIRPR","XEUOF","BBEFP","DHRFR","GCSOF","XPROR","KERFF"}, /* SURF */
    {"KMWOF","LFEOR","BGRFF","TDEOF","KIAOP","KBWFP","PJROR","GDAFF","LNEOR","XLEPP"}, /* PSYROCK */
    {"XPRFR","BMAOR","KFAFF","TIROR","LMWPP","XNRPF","KBEOR","PIRFF","XOUOR","GLCFP"}, /* PROG */
    {"BISOR","XFSOF","PNROR","GPSFF","TISOR","XNSPR","BJRFF","DFUOR","GISOR","BFRPF"}, /* FUNKROK */
    {"GPCFF","KJEWF","PGROR","TDSFF","LJAWF","BGRPF","XJUOR","PGSOF","KDCFP","GFRWR"}, /* SOUTH */
    {"KBAFP","TDCFF","LPAFP","PGRFF","KJAWF","KPCOP","LEAFP","BDCFF","GJSWR","LGCFR"}, /* FOLK */
    {"KPWFP","LPEPP","TMWOF","GLRFR","KDWPP","LPEOR","KPEFP","XLUFR","KMAOP","TNCFF"}, /* POST */
    {"LFWOR","KDWFP","KPEOP","GAWPP","XDRFR","KNEOR","BFWOF","DIEPR","TMWFR","LBEFP"}, /* SHOEGAZ */
    {"TDCOF","KFCFP","XHUOR","LDEOR","GDCFR","BGROR","XESPF","PKRFF","GPSOR","DHUOR"}, /* GLAM */
    {"DHROR","KFCFF","PERPR","XHUFP","LDROR","TPUOR","GFRFF","BIRPR","DESOF","XGROR"}, /* POPPUNK */
    {"TGUFP","XPUFP","LDRFP","PPROR","XGRPF","DPRFR","BCRPP","XDROR","TPUPR","GPRFF"}, /* METAL */
    {"DHUPR","XHRPR","PERPF","XLUOP","BPRPR","PHRPF","DHUOF","XFROR","TGRPF","XDUFP"}, /* THRASH */
    {"XAWPP","KDEFP","BPRPP","TACPF","LAWPP","BAWPF","TCUFP","XDRPP","KMWFP","XACPP"}, /* DOOM */
    {"BPRFF","XDRPF","BBRPP","TGROR","LAWFP","PPRFF","XPRPR","TMRFF","BCUFP","KAWPR"}, /* STONER */
};
static const uint16_t intro_pulse[16] = {
    0x0001,0x0401,0x0111,0x1041, 0x5555,0x0441,0x4545,0x5155,
    0x2489,0x8989,0x9249,0x1249, 0x0201,0x4491,0x2495,0x4101
};
static const char *intro_cue(void) { return intro_score[chord_genre][piece_slot]; }
static int intro_last(void) { return en_part_bar == en_part_length(PART_INTRO); }

static uint16_t intro_grid(void)
{
    const char *c = intro_cue();
    uint16_t pulse = intro_pulse[c[1]-'A'];
    /* Each accent figure has a reply, a development and a cadence.
     * Leave the downbeat open in some replies. No accumulating hits. */
    static const uint16_t follow[16][3] = {
        {0x0400,0x0101,0x0041}, {0x4081,0x0201,0x0104},
        {0x0411,0x1141,0x0111}, {0x2084,0x1041,0x0241},
        {0x4545,0x5155,0x0545}, {0x2101,0x0449,0x0101},
        {0x4145,0x4545,0x0505}, {0x5451,0x4555,0x0155},
        {0x4284,0x2489,0x0481}, {0x0901,0x8909,0x0809},
        {0x8249,0x9049,0x0249}, {0x2492,0x9249,0x0125},
        {0x0081,0x0801,0x0041}, {0x2242,0x4491,0x0249},
        {0x4925,0x9249,0x0495}, {0x0440,0x4105,0x0101}
    };
    unsigned phase=(en_part_bar-1u)&3u;
    if (phase) pulse=follow[c[1]-'A'][phase-1];
    if (en_part_bar>4 && (en_part_bar&4))
        pulse=(pulse&0x00ff) | (ROCK[chord_genre].bass&0xff00);
    if (intro_last()) {
        if (c[4]=='P') pulse = (pulse & 255) | 0x100;
        if (c[4]=='R') pulse |= ROCK[chord_genre].swing >= 25 ? 0x9000 : 0x5000;
        if (c[4]=='F') pulse &= 0x0fff;
    }
    return pulse;
}
static uint16_t intro_bass(void)
{
    const char *c = intro_cue();
    uint16_t mask = intro_grid();
    if (en_part_bar == 1) {
        if (*c=='K') return 0;
        if (*c=='D' || *c=='T') return (mask & 0xff00) | 0x100;
    }
    /* Drop out under the keyboard answer; leave a pickup for the band. */
    if (en_part_bar==2 && !intro_last()) {
        if (*c=='B' && c[2]!='W') return ROCK[chord_genre].swing>=25 ? 0x8800 : 0x4400;
        if (*c=='L') return mask&0xff00;
    }
    if ((en_part_bar&3)==3 && !intro_last()) {
        /* Give the middle of the phrase to the bass. Keep a pedal low,
         * jump early to the octave, or walk into the following chord. */
        if (*c=='D') mask=ROCK[chord_genre].bass;
        if (*c=='L') mask &= 0xff01;
        switch (c[3]) {
        case 'P': return (mask&0xff) | (chord_genre==20 ? 0x0400 : 0x0100);
        case 'O': return (mask&0xff) | 0x4200;
        case 'W': return (mask&0xff) | 0x8900;
        default:  return (mask&0xff) | (ROCK[chord_genre].swing>=25 ? 0x0800 : 0x0400);
        }
    }
    return mask;
}
static int intro_interval(int st)
{
    /* Let exposed roots ring; clip the short upbeat pickups. */
    if (!bl_beat) {
        if (!(intro_bass() & (0x1eu << st))) bl_touch=BL_RING;
        return 0;
    }
    if (st&1) bl_touch=BL_PALM;
    switch (intro_cue()[3]) {
    case 'W':
        if ((bl_beat & 3)==1 && chord_nt>1) return (chord_pcs[1]+12-chord_pcs[0])%12;
        return (bl_beat & 3)==2 ? bl_fifth() : 0;
    case 'F': return bl_beat & 1 ? bl_fifth() : 0;
    case 'O': return (st & 3) || st>=12 ? 12 : bl_fifth();
    default:
        if (st & 3) bl_touch=BL_PALM;
        return 0;
    }
}
static uint8_t intro_keys(int st)
{
    const char *c = intro_cue();
    int first = en_part_bar==1, answer = !(en_part_bar&1);
    if (first && (*c=='P' || *c=='B' || *c=='D')) return 0;
    if (first && *c=='T' && st<8) return 0;
    if (intro_last() && c[4]=='P' && st>8) return 0;
    const int swing = ROCK[chord_genre].swing>=25;
    const int phase = (en_part_bar-1u)&3u;
    uint16_t beat = (uint16_t)(1u<<st);
    uint16_t pulse = intro_grid();
    if (first && *c=='X') return pulse & beat ? (st ? 5 : 15) : 0;

    /* Keys answer the bass in its gaps. Only a scored unison should
     * double the riff throughout. The last bar leaves room for the fill. */
    if (intro_last() && c[4]=='F' && st>=12) return 0;
    switch(c[2]) {
    case 'W':
        if (!st || (first && *c=='T' && st==8)) return 15;
        return answer && st==(swing ? 11 : 10) ? 12 : first && st>=8 && (beat & pulse) ? 6 : 0;
    case 'E': {
        static const uint16_t echoes[]={0x0401,0x2080,0x0104,0x0041};
        if (!(beat & echoes[phase])) return 0;
        return st<5 ? 12 : answer ? 3 : 6;
    }
    case 'R': {
        /* Let the first half of the figure speak on bass alone. */
        static const uint16_t reply[]={0x0441,0x4280,0x1041,0x0104};
        uint16_t riff=first ? pulse : reply[phase];
        if (first && *c=='T') riff |= 0x100;
        if (!first && *c=='B' && phase==1) riff=0x0041;
        if (phase==2 && c[4]=='P') riff=0x0040;
        if (swing && !first) riff=answer ? 0x8808 : 0x0901;
        return riff & beat ? ((st<8)^answer ? 5 : 6) : 0;
    }
    case 'C':
        if (answer && !intro_last()) return st==(swing ? 7 : 6) ? 7 : 0;
        if (!st) return 15;
        return (st>=8 && (beat & pulse)) || (first && *c=='T' && st==8) ? 7 : 0;
    case 'S': {
        static const uint16_t chops[]={0x2084,0x0440,0x4824,0x0084};
        static const uint16_t shuffle[]={0x0808,0x8080,0x0888,0x0081};
        if (first && *c=='K' && !st) return 7;
        return beat & (swing ? shuffle[phase] : chops[phase]) ? (st<8 ? 6 : 12) : 0;
    }
    case 'A': {
        /* Broken chords breathe between the pairs, never four quarters. */
        static const uint8_t stops[4][4]={{0,2,8,14},{2,6,9,14},{0,6,8,11},{0,3,8,14}};
        static const uint8_t notes[2][4]={{1,4,2,8},{8,2,4,1}};
        for (int j=0;j<4;j++) if (st==stops[phase][j]) return notes[answer][j];
        return 0;
    }
    default: return pulse & beat ? (st ? 7 : 15) : 0;
    }
}

/* Only embellish the original Intro pattern. Explicit lane sources, step
 * edits, live fills, alternate meters and manual time remain in control. */
static int intro_drums(uint16_t *d)
{
    if (en_part!=PART_INTRO || en_meter || en_feel || en_live || par[P_TIME] ||
        fill_bar || fill_hold || dd_fill || sec!=SEC_GROOVE) return 0;
    const int g=chord_genre, rim=g==1 || g==5 || g==13;
    const rock_t *r=ROCK+g;
    const uint16_t original[]={r->kick&0x1111, rim?0:r->snare, rim?r->snare:0, 0x1111,0,0};
    for (int l=0;l<EN_NDRUM;l++) if (en_pats[0][l]!=original[l]) return 0;
    const char *c=intro_cue();
    uint16_t pulse=intro_grid();
    int first=en_part_bar==1;
    d[L_KICK]=r->kick | (pulse & 0x0441);
    d[L_SNARE]=r->snare;
    d[L_CLAP]=0;
    d[L_HAT]=r->hat;
    d[L_OHAT]=r->open & (en_part_bar & 1 ? 0x00ff : 0xff00);
    d[L_PERC]=r->tom;
    if (rim && (first || g==13 || en_part_bar==2)) {
        d[L_CLAP]=d[L_SNARE]; d[L_SNARE]=0;
    }
    if (first) {
        switch (*c) {
        case 'K': case 'B': case 'L':
            for (int i=0;i<EN_NDRUM;i++) d[i]=0;
            break;
        case 'D':
            d[L_SNARE]|=pulse&0x00fe; d[L_HAT]&=0xff00;
            d[L_PERC]|=0x40 & ~d[L_SNARE]; break;
        case 'T':
            d[L_KICK]=0x101; d[L_PERC]=pulse | 0x51;
            d[L_SNARE]=0x1000; d[L_CLAP]=0; d[L_HAT]=0; d[L_OHAT]=0x100; break;
        case 'X':
            d[L_KICK]=pulse; d[L_SNARE]=pulse & 0x1110;
            d[L_CLAP]=d[L_PERC]=0; d[L_OHAT]=1; d[L_HAT]=pulse & 0x4444; break;
        case 'P': d[L_KICK]=pulse; d[L_HAT]&=0x1111; break;
        }
    } else if (en_part_bar==2 && (*c=='K' || *c=='L')) {
        d[L_KICK]=pulse&0x1111; d[L_HAT]&=0x1111; d[L_OHAT]=0;
    }
    if (intro_last() && c[4]=='P') {
        for (int l=0;l<EN_NDRUM;l++) d[l]&=0xff;
        d[L_KICK]|=0x100; d[L_OHAT]|=0x100;
    }
    d[L_HAT]&=~(d[L_OHAT]|d[L_PERC]);
    return 1;
}
