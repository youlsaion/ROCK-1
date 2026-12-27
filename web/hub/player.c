/* SPDX-License-Identifier: GPL-3.0-only
 * VIBE FM Web Player front end. Same FM-1 simulation as web/emu. */
#include "vibe.h"
#include "vibe_gfx.h"
#include "app/plat.h"
#include "amb.h"
#include <string.h>
int memcmp(const void *,const void *,size_t);

void web_boot(void), web_render(uint32_t), web_master(uint32_t), web_seed(uint32_t);
void web_buttons(uint32_t), web_keys(uint32_t), web_enc(int,int32_t), web_midi(unsigned);
float *web_out_l(void), *web_out_r(void);
uint16_t *web_fb(void);
uint32_t web_lit_buttons(void), web_store_writes(void);
uint8_t *web_store(uint32_t);
int web_store_len(uint32_t);
void web_store_set_len(uint32_t,int);

static const int8_t buttons[VB_COUNT] = {
 B_FX,B_SEL,B_ENV,B_LFO,B_EDIT,B_GLO, B_SEL,B_OCTDN,B_OCTUP,B_ARP,
 B_HOME,B_SAVE,B_ARP,B_SEQ,B_PLAY,B_REC, B_HOME,B_HOME,-1,B_GLO,-1,
 B_REC,B_PLAY,B_PLAY,B_SEL
};
static const int8_t knobs[] = {EN_K1,EN_K2,EN_K3,EN_K4,EN_SELECT,EN_ALGO,EN_PRESET};
static uint32_t held, keys, pads, writes;
/* As on the FM-1, these are endless encoders. A mapped absolute
 * controller moves the encoder by the change in its position. */
static const vibe_param targets[]={
 {"algorithm","Algorithm",0,127,64,"",128,0},
 {"presets","Presets",0,127,64,"",128,0}
};
static int position[2]={64,64};
static float turns[VE_COUNT], step, phase, l0,r0,l1,r1;
static unsigned pos, ready;
static char filename[]="rock00.bin";
static uint8_t saved[OBJ_NOBJ][PLAT_STORE_MAX];
static int sizes[OBJ_NOBJ], failed;
static void slot(int i) {
 filename[4]='0'+i/10; filename[5]='0'+i%10;
}
static void flush_files(void) {
 if(writes==web_store_writes())return;
 writes=web_store_writes();failed=0;
 for(int i=0;i<OBJ_NOBJ;i++){
  int n=web_store_len(i);
  if(n<=0 || (sizes[i]==n && !memcmp(saved[i],web_store(i),n)))continue;
  slot(i);
  if(vibe_store_write(filename,web_store(i),n)<0){failed=1;continue;}
  sizes[i]=n;memcpy(saved[i],web_store(i),n);
 }
}
void vibe_on_init(float sr) {
 vibe_params(targets,2);
 step=44100.f/(sr>=8000.f && sr<=384000.f?sr:48000.f);
 for(int i=0;i<OBJ_NOBJ;i++){
  slot(i);
  int n=vibe_store_read(filename,saved[i],PLAT_STORE_MAX);
  if(n>0 && n<=(int)PLAT_STORE_MAX){
   sizes[i]=n;memcpy(web_store(i),saved[i],n);web_store_set_len(i,n);
  }
 }
 web_seed(37);web_master(2800);web_boot();
}
void vibe_on_event(const vibe_event *e) {
 unsigned id=e->id;
 if(e->type==VIBE_EV_BUTTON && id<VB_COUNT){
  if(id==VB_LEFT || id==VB_RIGHT){if(e->down)web_enc(EN_SELECT,id==VB_LEFT?-1:1);return;}
  if(id==VB_STOP && e->down && !en_playing && !en_count_beat)return;
  if(e->down)held|=1u<<id;else held&=~(1u<<id);
  uint32_t mask=0;
  for(int i=0;i<VB_COUNT;i++)if((held>>i&1u)&&buttons[i]>=0)mask|=1u<<buttons[i];
  web_buttons(mask);
 }else if(e->type==VIBE_EV_ENCODER && id<VE_COUNT){
  float d=e->value;
  if(!(d>=-128 && d<=128))return;
  turns[id]+=d;
  int n=(int)turns[id];turns[id]-=n;
  if(n)web_enc(knobs[id],n);
  if(n && (id==VE_B || id==VE_DATA)){
   int j=id==VE_DATA;
   position[j]=(position[j]+n)&127;
   vibe_param_set(j,position[j]);
  }
 }else if(e->type==VIBE_EV_PARAM && id<2 && e->value>=0 && e->value<=127){
  int target=(int)(e->value+.5f);
  web_enc(id?EN_PRESET:EN_ALGO,target-position[id]);
  position[id]=target;
 }else if((e->type==VIBE_EV_KEY && id<25)||(e->type==VIBE_EV_PAD && id<16)){
  uint32_t *m=e->type==VIBE_EV_KEY?&keys:&pads;
  if(e->down)*m|=1u<<id;else *m&=~(1u<<id);
  web_keys(keys|pads);
 }else if(e->type==VIBE_EV_MIDI){
  web_midi((unsigned)e->midi[0]<<8|(unsigned)e->midi[1]<<16|(unsigned)e->midi[2]<<24);
 }else if(e->type==VIBE_EV_SAVE)flush_files();
}
/* Keep the FM-1 clock at 44.1 kHz across arbitrary host block boundaries. */
void vibe_on_audio(const float *in,float *l,float *r,int frames) {
 (void)in;
 if(step==1.f){
  web_render(frames);memcpy(l,web_out_l(),frames*sizeof(float));memcpy(r,web_out_r(),frames*sizeof(float));return;
 }
 for(int i=0;i<frames;i++){
  while(phase>=1.f || ready<2){
   if(pos==0)web_render(128);
   l0=l1;r0=r1;l1=web_out_l()[pos];r1=web_out_r()[pos];pos=(pos+1)&127;
   if(ready<2)ready++;else phase-=1.f;
  }
  l[i]=l0+(l1-l0)*phase;r[i]=r0+(r1-r0)*phase;phase+=step;
 }
}
void vibe_on_draw(uint16_t *dst) {
 static const char *const labels[]={"FX","SEL","ENV","LFO","EDIT","GLO"};
 static const char *const side[]={"HOME","SAVE","ARP","SEQ","PLAY","REC"};
 flush_files();
 vg_clear(0x141113);
 const uint16_t *src=web_fb();
 for(int y=0;y<320;y++)for(int x=0;x<320;x++){
  uint16_t v=src[(y*3/4)*240+x*3/4];
  dst[y*480+80+x]=__builtin_bswap16(v);
 }
 /* The FM-1 panel crops the two side strips. The generic player
  * shows them, so keep all essential content in the middle square. */
 vg_text("ROCK-1",40,16,VG_BIG,0xffcf43,VG_CENTER);
 vg_text(EN_VERSION,40,46,VG_SMALL,0xfff3d8,VG_CENTER);
 vg_text("A",40,104,VG_BIG,0xffcf43,VG_CENTER);
 vg_text("Page",40,130,VG_MED,0xfff3d8,VG_CENTER);
 vg_text("B",40,176,VG_BIG,0xffcf43,VG_CENTER);
 vg_text("Algo",40,202,VG_MED,0xfff3d8,VG_CENTER);
 vg_text("DATA",40,248,VG_BIG,0xffcf43,VG_CENTER);
 vg_text("Piece",40,274,VG_MED,0xfff3d8,VG_CENTER);
 vg_text("GLO +",440,22,VG_MED,0xffcf43,VG_CENTER);
 vg_text("DATA",440,42,VG_MED,0xffcf43,VG_CENTER);
 vg_text("Genre",440,65,VG_MED,0xfff3d8,VG_CENTER);
 vg_text("ARP",440,134,VG_BIG,0xffcf43,VG_CENTER);
 vg_text("Jam",440,161,VG_MED,0xfff3d8,VG_CENTER);
 vg_text("SEL +",440,231,VG_MED,0xffcf43,VG_CENTER);
 vg_text("PLAY",440,251,VG_MED,0xffcf43,VG_CENTER);
 vg_text("Smart DJ",440,274,VG_MED,0xfff3d8,VG_CENTER);
 if(failed)vg_text("SAVE FAILED",240,130,VG_BIG,0xff5858,VG_CENTER);
 for(int i=0;i<6;i++){vibe_label(VB_F1+i,labels[i]);vibe_label(VB_K1+i,side[i]);}
 for(int i=0;i<VB_COUNT;i++)if(buttons[i]>=0 && i!=VB_STOP)
  vibe_led_button(i,0xffca40,(web_lit_buttons()>>buttons[i])&1);
 for(int i=0;i<16;i++)vibe_led_pad(i,0xffca40,((pads|keys)>>i)&1);
}
