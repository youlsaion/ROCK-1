/* SPDX-License-Identifier: GPL-3.0-only */
/* Draw on the existing canvas in two halves. No extra framebuffer. */
#define LAND_GREEN RGB(101,245,139)
static unsigned landing_mask(unsigned current, unsigned tones, int root)
{
    unsigned guide=0xc18u<<root; /* minor/major third and seventh */
    unsigned hits=tones&(guide|(guide>>12));
    if (hits) return hits;
    for (int dist=0;dist<=6;dist++) for (int j=0;j<12;j++) {
        int pc=(root+j)%12;
        if ((tones>>pc&1) && ((current>>((pc+dist)%12)|current>>((pc+12-dist)%12))&1))
            return 1u<<pc;
    }
    return tones & -tones;
}

static unsigned guitar_next(unsigned tones,char *label)
{
    int pcs[4],left,shift,n=en_guitar_next(pcs,&left,&shift);
    unsigned next=0;
    for (int i=0;i<n;i++) next|=1u<<pcs[i];
    if (!next || next==tones) return 0;
    if (label) {
        int key=(sound_root()+24+shift-en_step_shift)%12;
        en_chord_spelled(pcs,n,label,spelling_for(key));
    }
    return en_playing && left<=ui.land_beats ? landing_mask(tones,next,pcs[0]) : 0;
}

static const char *const strings[]={"e","B","G","D","A","E"};
static void draw_guitar_zoom(void)
{

    static const char *const degree[]={"R","b2","2","b3","3","4","b5","5","b6","6","b7","7"};
    static const char *const display[]={"SCALE","TONES","DEG","ARP DEG"};
    static const char *const lead[]={"OFF","1 BEAT","2 BEATS"};
    static const char *const knobs[]={"PATTERN","SHOW","LAND","TEMPO"};
    char now[16],next[16]="-",bpm[12],num[8];
    unsigned tones=en_live_tones(), targets=guitar_next(tones,next);
    unsigned h=hash(0x47554954u,tones|(en_chord_root<<12)|(sound_root()<<20));
    h=hash(h,targets|(ui.land_beats<<12)|(ui.tones_only<<15)|(ui.guitar[0]<<17)|(ui.theme<<20));
    h=hash(h,proj.pool|(proj.genre<<12)|(proj.par[P_MODE]<<20));
    int tempo=en_train_bpm?en_train_bpm:proj.par[P_TEMPO];
    h=hash(h,tempo);
    for (int i=0;next[i];i++) h=hash(h,next[i]);
    if (ui.sig[1]==h) return;
    ui.sig[1]=h;ui.sig[0]=ui.sig[2]=0;
    int pair[6][2]={{0}},first=guitar_window(pair);
    unsigned pool=solo_pool(),avoid=solo_cautions(tones);
    const char *const *names=song_spelling();
    en_live_spelled(now,names);
    itoa_u(tempo,bpm);
    for (int half=0;half<2;half++) {
        cv_begin(240,120,K_BG);
        if (!half) {
            text_c(54,3,&FONT_B,now,KC_CHORD);
            text_c(120,5,&FONT_XS,"NEXT",K_DIM);
            text_c(188,3,&FONT_B,next,targets?LAND_GREEN:K_TEXT);
            for (int j=0;j<5;j++) {
                itoa_u(first+j,num);
                text_c(43+42*j,27,&FONT_XS,num,K_DIM);
            }
        }
        for (int j=0;j<=5;j++) cv_rect(22+j*42,half?0:45,1,75,K_LINE);
        for (int row=0;row<3;row++) {
            int i=row+3*half,y=12+25*row+(half?0:45);
            text_c(10,y-5,&FONT_XS,strings[i],K_DIM);
            cv_rect(22,y,211,1,K_LINE);
            for (int j=0;j<5;j++) {
                int x=43+42*j,pc=(solo_open_pc[i]+first+j)%12;
                unsigned bit=1u<<pc;
                if (!(bit&((ui.tones_only&1)?tones:(tones|targets|pool)))) continue;
                int core=pair[i][0]==first+j || pair[i][1]==first+j;
                uint16_t color=pc==en_chord_root%12?KC_MOVE:bit&tones?KC_CHORD:core?K_TEXT:K_DIM;
                int passing=(bit&avoid)&&!(bit&tones);
                if (bit&targets) cv_round(x-17,y-12,35,24,6,LAND_GREEN);
                if (pc==sound_root()) cv_round(x-14,y-10,29,20,6,K_ACC);
                cv_round(x-12,y-8,25,16,6,passing?K_BG:color);
                text_c(x,y-FONT_XS.h/2,&FONT_XS,passing?"X":ui.tones_only>=2?degree[(pc+12-sound_root())%12]:names[pc],passing?KC_MUTE:K_BG);
            }
        }
        if (half) {
            const char *values[]={guitar_box[ui.guitar[0]],display[ui.tones_only],lead[ui.land_beats],bpm};
            for (int j=0;j<4;j++) {
                text_c(30+60*j,85,&FONT_XS,knobs[j],K_DIM);
                text_c(30+60*j,102,&FONT_XS,values[j],j==2&&ui.land_beats?LAND_GREEN:K_TEXT);
            }
        }
        cv_blit(0,half*120);
    }
}
