static void note_mark(int x,int y,uint16_t color)
{
    cv_rect(x,y+9,6,4,color);
    cv_rect(x+1,y+8,5,1,color);
    cv_rect(x+4,y,2,11,color);
    cv_rect(x+6,y+1,3,3,color);
    cv_rect(x+8,y+3,2,3,color);
}
static void manager_draw(void)
{
    int mode=ui.song_menu, a=manager.action;
    cv_begin(240,MAIN_H,K_BG);
    const char *head=mode==LIB_RECENT ? "RECENT DJ" : mode==LIB_MENU ? "SONG MANAGER" : mode==LIB_NAME ? "RENAME" :
        mode==LIB_FULL ? "JAM MEMORY FULL" : mode==LIB_ASK ? actions[a] :
        mode==LIB_COPY ? "SAVE AS" : "MY SONGS";
    cv_text(6,1,&FONT_B,head,K_ACC);
    if (mode==LIB_RECENT) {
        cv_text(118,5,&FONT_XS,"K1",K_DIM);
        cv_text(138,5,&FONT_XS,dj_profiles[dj_profile],K_ACC);
        if(!recent_count) text_c(120,68,&FONT_S,"START DJ WITH SEL + PLAY",K_TEXT);
        int start=ui.song_index>4 ? ui.song_index-4 : 0;
        for(int j=start;j<recent_count && j<start+5;j++){
            dj_recent_t *a=recent_at(j);
            int id=a->row.source-1,y=24+(j-start)*23,sel=j==ui.song_index;
            cv_rect(4,y,232,21,sel ? K_ACC : K_PANEL);
            if(favorite_has(id)) cv_text(7,y+4,&FONT_XS,"*",sel ? K_BG : K_ACC);
            cv_text(18,y+4,&FONT_XS,a->title,sel ? K_BG : K_TEXT);
            const char *genre=en_genre_name(id/NPIECES);
            cv_text(230-text_w(&FONT_XS,genre),y+4,&FONT_XS,genre,sel ? K_BG : K_DIM);
        }
    } else if (mode==LIB_MENU) {
        for (int j=0;j<ACT_COUNT;j++) {
            int y=21+j*17;
            if (a==j) cv_rect(4,y,232,17,K_ACC);
            cv_text(12,y+1,&FONT_S,j==ACT_DELETE && jr.dirty ? "Discard new JAM" : actions[j],j==a ? K_BG : K_TEXT);
        }
    } else if (mode==LIB_NAME) {
        for (int j=0;j<NAME_LEN;j++) {
            char ch[2]={manager.draft[j],0};
            int x=6+j*19, sel=j==manager.cursor;
            cv_rect(x,44,18,31,sel ? K_ACC : K_PANEL);
            text_c(x+9,50,&FONT_B,ch,sel ? K_BG : K_TEXT);
        }
        text_c(120,94,&FONT_XS,"CLEAR ALL FOR DEFAULT TITLE",K_DIM);
    } else if (mode==LIB_ASK) {
        jr_header_t *r=&jr_page[0].h;
        const char *t=a==ACT_DELETE && jr.dirty ? song_title(r->source,r->personal) : song_title(jr_source(),active_song);
        text_c(120,36,&FONT_S,t,K_TEXT);
        text_c(120,74,&FONT_S,a==ACT_FACTORY ? "Reset arrangement?" : a==ACT_RELOAD ?
            "Discard unsaved edits?" : jr.dirty ? "Discard new take?" : "Delete saved take?",K_ACC);
        text_c(120,103,&FONT_XS,a==ACT_FACTORY ? "JAM IS KEPT" : a==ACT_RELOAD ?
            "INCLUDES UNSAVED JAM" : "ARRANGEMENT IS KEPT",K_DIM);
    } else if (mode==LIB_FULL) {
        cv_text(6,26,&FONT_XS,"REPLACE RECORDING ONLY",K_DIM);
        for (int j=0;j<2;j++) {
            jr_header_t *r=&jr.slot[j];
            int sel=j==manager.replace, y=46+46*j;
            cv_rect(4,y,232,43,sel ? K_ACC : K_PANEL);
            cv_text(10,y+3,&FONT_S,song_title(r->source,r->personal),sel ? K_BG : K_TEXT);
            char tag[4], n[10];
            if (r->personal) song_tag(tag,r->personal);
            cv_text(10,y+23,&FONT_XS,r->personal ? tag : en_genre_name(r->source/NPIECES),sel ? K_BG : K_DIM);
            if (!r->personal) cv_text(80,y+23,&FONT_XS,piece_name(r->source%NPIECES),sel ? K_BG : K_DIM);
            itoa_u(r->count,n);
            cv_text(178-text_w(&FONT_XS,n),y+23,&FONT_XS,n,sel ? K_BG : K_TEXT);
            cv_text(182,y+23,&FONT_XS,r->count==1 ? "NOTE" : "NOTES",sel ? K_BG : K_TEXT);
        }
    } else {
        cv_text(140,4,&FONT_XS,"SELECT  SLOT",K_DIM);
        int start=ui.song_index<2 ? 0 : ui.song_index>SONG_COUNT-3 ? SONG_COUNT-5 : ui.song_index-2;
        for (int j=start;j<start+5;j++) {
            int y=24+(j-start)*23, src=song_source[j]-1, sel=j==ui.song_index;
            char tag[4]; song_tag(tag,j+1);
            cv_rect(4,y,232,21,sel ? K_ACC : K_PANEL);
            cv_text(9,y+3,&FONT_S,tag,sel ? K_BG : K_ACC);
            const char *title=src<0 ? "Empty" : song_title(src,j+1);
            int compact=text_w(&FONT_S,title)>113;
            cv_text(46,y+(compact ? 4 : 3),compact ? &FONT_XS : &FONT_S,title,sel ? K_BG : src<0 ? K_DIM : K_TEXT);
            if (src>=0) {
                const char *g=en_genre_name(src/NPIECES);
                if (take_slot(src,j+1)>=0) note_mark(160,y+4,sel ? K_BG : K_FROST);
                cv_text(230-text_w(&FONT_XS,g),y+4,&FONT_XS,g,sel ? K_BG : K_DIM);
            }
        }
    }
    cv_blit(0,MAIN_Y);
}
static void manager_hints(void)
{
    int mode=ui.song_menu;
    const char *top=mode==LIB_RECENT ? "PLAY  Song    SAVE  Take" : mode==LIB_MENU ? "SELECT  Choose" : mode==LIB_NAME ? "SELECT  Move    K1  Letter" :
        mode==LIB_ASK ? "SAVE  Confirm" : mode==LIB_FULL ? "SELECT  Recording" :
        mode==LIB_COPY ? "SAVE  Copy song" : "PLAY  Load song";
    const char *mid=mode==LIB_RECENT ? "GLO  Favorite    K1  DJ mix" : mode==LIB_MENU ? "SAVE  Open" : mode==LIB_NAME ? "EDIT  Clear    SAVE  Store" :
        mode==LIB_FULL ? (ui.song_confirm ? "Replace? SAVE again" : "SAVE  Replace") :
        mode==LIB_ASK ? "" : ui.song_confirm==2 ? "Replace song + JAM? SAVE" :
        ui.song_confirm==1 ? "Lose unsaved edits? PLAY" : ui.song_confirm==4 ? "Empty slot" :
        mode==LIB_COPY && here() ? "Includes JAM" : "SELECT  Slot";
    cv_begin(240,KNB_H,K_BG);
    text_c(120,3,&FONT_S,top,K_TEXT);
    text_c(120,24,&FONT_S,mid,K_ACC);
    text_c(120,47,&FONT_XS,"HOME  CANCEL",K_DIM);
    cv_blit(0,KNB_Y);
}
