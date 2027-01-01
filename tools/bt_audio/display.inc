/* Time-stamped presentation state. Never overwrite the live engine or MIDI clock. */
typedef struct {
    uint32_t stamp;
    uint16_t tones,pool;
    uint8_t beat,part,bar,next,len,root,key,ending;
    int8_t pos,shift;
    uint8_t scripted,steps[8],kind[8],dur[8],duration;
    uint8_t n,pcs[4],left;
    int8_t next_shift;
    char name[16];
} bt_view;
static bt_view history_bt[22] PLAT_POOL;
static const bt_view *shown;
static void sync_visual(void)
{
    static unsigned head,count,slot;
    unsigned now=plat_ms(),id=proj.genre*256u+proj.piece;
    if (id!=slot || !fifo_active || !radio_cfg.lag || (!en_playing && !en_count_beat)) count=0;
    slot=id;
    if (!count || now-history_bt[head].stamp>=25) {
        head=(head+1)%22;
        bt_view *v=history_bt+head;
        memset(v,0,sizeof *v);
        v->stamp=now;
        v->beat=en_count_beat;
        v->part=en_part; v->bar=en_part_bar; v->next=en_part_next;
        v->len=en_part_length(v->part); v->ending=en_ending;
        v->root=en_chord_root; v->key=sound_root(); v->shift=en_step_shift;
        v->tones=en_live_tones();v->pool=pool_abs();
        en_live_spelled(v->name,song_spelling());
        int left=0,shift=0,pcs[4]={0},duration=1;
        v->n=en_guitar_next(pcs,&left,&shift);
        v->next_shift=shift;v->left=left;
        for(int i=0;i<4;i++)v->pcs[i]=pcs[i];
        int p=en_part_chart(v->steps,&duration);
        v->scripted=p<0 && en_prog_pos>=0 && en_prg_get(proj.prg,EN_PRG_PLAY,1) && pg_any(proj.prg);
        v->pos=p>=0?p:v->scripted?en_prog_pos:en_walk_view(v->steps);
        v->duration=duration;
        for(int i=0;i<8;i++) {
            v->kind[i]=en_section_kind(i);
            v->dur[i]=en_display_duration(i,duration);
        }
        if (count<22) ++count;
    }
    shown=history_bt+head;
    for(unsigned i=1;i<count && now-shown->stamp<radio_cfg.lag;i++)
        shown=history_bt+(head+22-i)%22;
}
static int visual_next(int pcs[4],int *left,int *shift)
{
    for(int i=0;i<4;i++) pcs[i]=shown->pcs[i];
    *left=shown->left; *shift=shown->next_shift;
    return shown->n;
}
