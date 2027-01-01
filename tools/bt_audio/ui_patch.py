import re
ui=src+'app/ui.c'
root=Path('tools/bt_audio')
patch(ui,'#define NFXP 41','#define NFXP 42\n#define FXP_RADIO 41')
patch(ui,'[FXP_HEALTH]={','[FXP_RADIO]={"Bluetooth Audio",63,0,{{"",KN_NONE,0,0,0},{"",KN_NONE,0,0,0},{"",KN_NONE,0,0,0},{"",KN_NONE,0,0,0}}},\n    [FXP_HEALTH]={')
patch(ui,'FXP_SMART+1, 24, 26,','FXP_SMART+1, FXP_RADIO+1, 24, 26,')
# Consume both keys before transport dispatch. GLO can already be held for Mix.
patch(ui,'            if (i == B_PLAY)                   /* transport on the press */','''            if (i == B_PLAY && btn == ((1u << B_GLO) | m)) {
                ui.btn_used |= btn;
                ui.fx_menu = 1;
                ui.fx_page = FXP_RADIO + 1;
                ui.lock_mode = 0;
                ui.msg_until = 0;
                ui.sig[0] = ui.sig[1] = ui.sig[2] = 0;
                continue;
            }
            if (i == B_PLAY)                   /* transport on the press */''')
page='ui.fx_menu && ui.fx_page==FXP_RADIO+1 && !ui.song_menu && !ui.help'
patch(ui,'            if (i == B_SAVE) {','            if (i==B_SEL && btn==sel && '+page+') { ui.btn_used|=sel; radio_choose(); continue; }\n            if (i == B_SAVE) {')
patch(ui,'if (ui.brand && !ui.zoom && !ui.fx_menu) continue;', 'if ('+page+') { if(!btn) probe_turn(i,e); continue; }\n            if (ui.brand && !ui.zoom && !ui.fx_menu) continue;')
patch(ui,'static void draw_brand_card(void)',(root/'audio_panel.inc').read_text()+'\nstatic void draw_brand_card(void)')
patch(ui,'    cv_scan = ui.scan;', '    cv_scan = ui.scan;')
patch(ui,'    health.last_draw = plat_ms();','''    health.last_draw = plat_ms();
    if ('''+page+''') {
        if (ui.sig[1]!=0x42545241 || plat_ms()-radio_draw_ms>=150u) {
            radio_draw_ms=plat_ms(); draw_audio_panel();
            ui.sig[0]=ui.sig[2]=0; ui.sig[1]=0x42545241;
        }
        leds(); ui.frame++;
        return;
    }''')
patch(ui,'    jr_tick();\n    autosave();','    jr_tick();\n    autosave();\n    sync_visual();')
s=Path(ui).read_text()
# Substitute reads only within rendering functions, never in controls or the engine.
def delayed(s):
 for a,b in [('en_part_length(en_part)','shown->len'),('en_part_length(p)','shown->len'),
             ('en_live_tones()','shown->tones'),('en_guitar_next(','visual_next('),
             ('en_section_kind(s)','shown->kind[s]'),('en_display_duration(s,duration)','shown->dur[s]'),
             ('sound_root()','shown->key'),('pool_abs()','shown->pool')]:
  s=s.replace(a,b)
 s=re.sub(r'en_live_spelled\((name|now),[^;]*\);',r'str_cpy(\1,shown->name,16);',s)
 for a,b in [('part','part'),('part_next','next'),('part_bar','bar'),('ending','ending'),('count_beat','beat'),('step_shift','shift'),('chord_root','root')]:
  s=re.sub(r'\ben_'+a+r'\b','shown->'+b,s)
 return s
i=s.index('static void draw_kit(void)')
j=s.index('const int p = en_part, bar',i)
k=s.index('    t[0] += bar',j)
s=s[:i]+(root/'display.inc').read_text()+s[i:j]+delayed(s[j:k])+s[k:]
i=s.index('static int solo_blues(void)')
j=s.index('static void draw_voice_panel(void)',i)
s=s[:i]+delayed(s[i:j])+s[j:]
g=Path(src+'app/guitar_zoom.inc')
g.write_text(delayed(g.read_text()))
i=s.index('    uint8_t walk[EN_PRG_N] = {0};\n    int duration = 1;\n    const int part_pos')
j=s.index('    const int beat = en_count_beat;',i)
k=s.index('/* the knob strip',j)
s=s[:i]+'''    const uint8_t *walk=shown->steps;
    int duration=shown->duration,scripted=shown->scripted,pos=shown->pos;
'''+delayed(s[j:k])+s[k:]
s=s.replace('!shift_show() && !en_count_beat &&','!shift_show() && !shown->beat &&')
Path(ui).write_text(s)

patch(ui,'    if (plat_usb_recording() && now - ui.loud_t < 1500u)', '''    if (fifo_active && (en_playing || en_count_beat || now-ui.loud_t<1500u || fifo_w!=fifo_r)) return;
    if (plat_usb_recording() && now - ui.loud_t < 1500u)''')
patch(ui,'    sync_visual();','''    probe_pump();
    sync_visual();
    probe_pump();
    bt_song=proj.genre*NPIECES+proj.piece;
    bt_paint_ms=fifo_active?bt_period(plat_ms()):0;''')
patch(ui,'    health.last_draw = plat_ms();','    bt_task=BT_DRAW;\n    health.last_draw = plat_ms();')
