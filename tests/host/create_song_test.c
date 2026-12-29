/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../../web/manager/engine.c"
#include "../../firmware/src/backup_proto.h"
int main(int argc,char **argv) {
    web_boot(); run_ms(UI_SPLASH_MS+1600);
    if (argc==2) {
        uint8_t wire[256],raw[BK_MAX];
        FILE *file=fopen(argv[1],"rb"); assert(file);
        size_t n=fread(wire,1,sizeof wire,file); fclose(file);
        bk_chunk_t c; bk_sess_t session={0};
        assert(n>2 && wire[0]==240 && wire[n-1]==247);
        assert(!bk_parse_chunk(wire+1,n-2,&c) && !bk_accept(&session,raw,&c));
        assert(bk_complete(&session,125,c.len));
        assert(!ui_create_song(raw,c.len,ui_title_revision()));
        boot(); run_ms(UI_SPLASH_MS+1600);
        assert(song_source[0]==11 && names.title[SONG_BASE][11]=='n');
        ui.song_index=0; load_song(0);
        assert(active_song==1 && proj.par[P_ROOT]==9 && take_controls[TK_TONE]==3);
        puts("Browser SysEx to firmware and reboot passed");
        return 0;
    }
    uint8_t packet[CS_SIZE+23]={1,1};
    uint8_t *v=packet+2;
    for(int src=0;src<SONG_BASE;src++){
        const uint8_t *initial=draft_default(src);
        assert(initial[CS_TONE]==(src&1 ? VOX_FEMALE : VOX_MALE));
    }
    static const int stored[]={0,1,2,3,4,5,6,7,24,25};
    memcpy(v,draft_default(7),CS_SIZE);
    for (int i=0;i<10;i++) {
        song_row_t row={0};
        v[CS_BASS]=i;
        assert(compose_row(v,&row));
        assert(row.rec[REC_PAR+P_DR_INST]==stored[i]);
        assert(unpack_record(row.rec,P_NPARAMS,&song_slot));
        assert(song_slot.par[P_DR_INST]==draft_bass(i));
        assert(!strcmp(draft_label(CS_BASS,i), EN_DRONE_SOUND[draft_bass(i)]));
    }
    memcpy(v,draft_default(7),CS_SIZE);
    v[CS_TONE]=4;
    memcpy(v+CS_SIZE,"Night Train",12);
    assert(ui_create_song(packet,60,0)==2);
    for(int j=0;j<4;j++){
        int i=(int[]){0,8,9,17}[j],bank=i/9;
        packet[1]=i+1;
        assert(song_read(bank));
        song_bank_t before=song_bank;
        wr32(packet+sizeof packet-8,compose_check(&before,song_bytes(&before)));
        assert(compose_row(v,&before.row[i%9]));
        wr32(packet+sizeof packet-4,compose_check(&before.row[i%9],sizeof(song_row_t)));
        uint32_t rev=ui_title_revision();
        assert(ui_create_song(packet,sizeof packet,rev+1)==5);
        packet[sizeof packet-8]^=1;assert(ui_create_song(packet,sizeof packet,rev)==5);packet[sizeof packet-8]^=1;
        v[CS_BPM]=0;assert(ui_create_song(packet,sizeof packet,rev)==2);v[CS_BPM]=draft[CS_BPM];
        pending_song=1;assert(ui_create_song(packet,sizeof packet,rev)==4);pending_song=0;
        assert(!ui_create_song(packet,sizeof packet,rev));
        assert(ui_create_song(packet,sizeof packet,ui_title_revision())==5);
        assert(song_read(bank));
        for(unsigned k=0;k<sizeof before;k++)assert(((uint8_t*)&before)[k]==((uint8_t*)&song_bank)[k]);
        assert(song_source[i]==8 && names.title[SONG_BASE+i][0]=='N');
    }
    boot(); run_ms(UI_SPLASH_MS+1600);
    assert(song_source[0]==8 && song_source[8]==8 && song_source[9]==8 && song_source[17]==8);
    assert(names.title[SONG_BASE+17][0]=='N');
    ui.song_index=17;load_song(0);
    assert(active_song==18 && take_controls[TK_TONE]==4 && proj.par[P_TEMPO]==v[CS_BPM]);
    assert(take_controls[TK_ID]==37);
    /* A linked take stays attached even when the current slot is refreshed. */
    uint8_t patch[24+sizeof(song_row_t)]={2,18,1};
    memcpy(patch+3,"Late Night",11);
    assert(song_read(1));
    song_bank_t prior=song_bank;
    wr32(patch+16,compose_check(&prior,song_bytes(&prior)));
    song_row_t *r=&prior.row[8];
    r->rec[REC_PAR+P_TEMPO]=118-en_param_info(P_TEMPO)->lo;
    memcpy(patch+24,r,sizeof *r);
    wr32(patch+20,compose_check(r,sizeof *r));
    jr_page_t recording={0};
    recording.h=(jr_header_t){JR_MAGIC,4,1,7,18,9,0,0,1};
    recording.note[0]=(jr_note_t){0,0,96,0,64};
    assert(!plat_store_save(OBJ_JAM_A,&recording,sizeof recording));
    jr_scan();jr_load();assert(here());
    uint32_t current=ui_title_revision();
    patch[2]=0;assert(ui_create_song(patch,sizeof patch,current)==5);patch[2]=1;
    patch[24]++;assert(ui_create_song(patch,sizeof patch,current)==5);patch[24]--;
    patch[16]^=1;assert(ui_create_song(patch,sizeof patch,current)==5);patch[16]^=1;
    song_dirty=1;assert(ui_create_song(patch,sizeof patch,current)==4);song_dirty=0;
    assert(ui_create_song(patch,sizeof patch,current)==0);
    assert(proj.par[P_TEMPO]==118 && active_song==18);
    assert(song_read(1) && !memcmp(&prior,&song_bank,sizeof prior));
    assert(!memcmp(store[OBJ_JAM_A],&recording,sizeof recording));
    assert(ui_create_song(patch,sizeof patch,ui_title_revision())==5);
    boot(); run_ms(UI_SPLASH_MS+1600);
    ui.song_index=17;load_song(0);jr_load();
    assert(here() && jr_at(0)->key==64 && proj.par[P_TEMPO]==118);
    assert(names.title[SONG_BASE+17][0]=='L');
    patch[1]=10;patch[2]=0;
    wr32(patch+16,compose_check(&song_bank,song_bytes(&song_bank)));
    assert(ui_create_song(patch,sizeof patch,ui_title_revision())==5);
    patch[1]=11;
    assert(!ui_create_song(patch,sizeof patch,ui_title_revision()));
    assert(song_source[10]==8 && here());
    puts("Edit current song, reboot, JAM, stale and copy protection passed");
    uint8_t chart[sizeof patch+EN_SECTION_BYTES]={0};
    memcpy(chart,patch,sizeof patch);
    chart[0]=3;chart[1]=18;chart[2]=1;
    chart[sizeof patch]=5;chart[sizeof patch+35]=64;
    wr32(chart+16,compose_check(&song_bank,song_bytes(&song_bank)));
    assert(ui_create_song(chart,sizeof chart,ui_title_revision())==2);
    wr32(chart+20,compose_check(chart+24,sizeof chart-24));
    assert(!ui_create_song(chart,sizeof chart,ui_title_revision()));
    boot();run_ms(UI_SPLASH_MS+1600);
    ui.song_index=17;load_song(0);jr_load();
    assert(here() && current_chart[0]==5 && current_chart[35]==64);
    assert(song_stage(11) && !song_commit() && song_read(1));
    assert(song_bank.charts[1][0]==0 && song_bank.charts[2][0]==5);
    puts("Section update, checksum, reboot and hardware copy passed");
    uint8_t timed[sizeof chart+3];
    memcpy(timed,chart,sizeof chart);
    timed[0]=4;
    timed[sizeof chart]=1|(2<<3)|(1<<6);
    timed[sizeof chart+1]=0;
    timed[sizeof chart+2]=0;
    wr32(timed+16,compose_check(&song_bank,song_bytes(&song_bank)));
    wr32(timed+20,compose_check(timed+24,sizeof timed-24));
    assert(!ui_create_song(timed,sizeof timed,ui_title_revision()));
    boot(); run_ms(UI_SPLASH_MS+1600);
    ui.song_index=17;load_song(0);jr_load();
    assert(here() && !en_form_length(PART_INTRO) && en_part_length(PART_VERSE)==4 && !en_form_length(PART_PRE));
    assert(song_read(1)&&song_bytes(&song_bank)==3833 && current_chart[0]==5);
    assert(song_stage(6)&&!song_commit()&&song_read(0)&&song_bank.lengths[6][0]==81);
    puts("Timing upgrade, JAM, reboot and cross-bank save passed");
    assert(song_read(1));
    timed[0]=5;
    uint8_t *order=timed+24+10+REC_CML1;
    order[0]=0x52;order[1]=0xb2;order[2]=3;order[3]=PART_CHORUS|(PART_SOLO<<3)|(PART_VERSE<<6);
    wr32(timed+16,compose_check(&song_bank,song_bytes(&song_bank)));
    wr32(timed+20,compose_check(timed+24,sizeof timed-24));
    assert(!ui_create_song(timed,sizeof timed,ui_title_revision()));
    boot();run_ms(UI_SPLASH_MS+1600);
    ui.song_index=17;load_song(0);jr_load();
    assert(here() && en_first_part()==PART_CHORUS && en_form_bars()==28);
    assert(song_stage(4)&&!song_commit()&&song_read(0)&&song_bank.row[4].rec[REC_CML1+2]==3);
    puts("Custom form on USB, reboot and copy passed");
    uint8_t local[EN_VAR_BYTES]={2,[12]=3,8,68,5}, readback[EN_VAR_BYTES];
    timed[0]=6;
    assert(variant_io(timed+24+10,local,1));
    assert(song_read(1));
    wr32(timed+16,compose_check(&song_bank,song_bytes(&song_bank)));
    wr32(timed+20,compose_check(timed+24,sizeof timed-24));
    assert(!ui_create_song(timed,sizeof timed,ui_title_revision()));
    boot();run_ms(UI_SPLASH_MS+1600);
    ui.song_index=17;load_song(0);jr_load();
    assert(here() && !memcmp(current_variants,local,sizeof local));
    assert(song_stage(4)&&!song_commit()&&song_read(0));
    assert(variant_io(song_bank.row[4].rec,readback,0));
    assert(!memcmp(readback,local,sizeof local));
    puts("Local chords and key on USB, reboot, JAM and hardware copy passed");
    project_piece(2);project_apply();
    assert(en_form_bars()==80);
    assert(en_form_length(PART_INTRO)==4);
    assert(take_controls[TK_TONE]==glob.voice-1);
    puts("Create M01 M09 M10 M18, readback, stale, busy, invalid and overwrite tests passed");
}
