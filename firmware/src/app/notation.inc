// SPDX-License-Identifier: GPL-3.0-only
/* Display names only. Keep pitch classes, MIDI and saved projects unchanged.
 * Match Song Manager's spellGuide, including its tie break and custom pools. */
static const char *const *spelling_for(int root)
{
    static const char *const flat[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
    static const char *const sharp[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
    static const char *const letters[][3]={
        {"C","C#","Cb"},{"D","D#","Db"},{"E","E#","Eb"},{"F","F#","Fb"},
        {"G","G#","Gb"},{"A","A#","Ab"},{"B","B#","Bb"}
    };
    static const uint8_t natural[]={0,2,4,5,7,9,11};
    static const uint8_t pent_min[]={0,2,3,4,6},pent_maj[]={0,1,2,4,5};
    static const char *names[12];
    static unsigned cached=~0u;
    int mode=proj.par[P_MODE],blues=proj.genre==EN_GENRE_BLUES;
    unsigned pool=proj.pool&4095, key=pool|(root<<12)|(mode<<16)|(blues<<20);
    if (key==cached) return names;
    const char *preferred=EN_NOTE_NAME[root];
    const char *const *fallback=(preferred[1]=='b'||root==5)?flat:sharp;
    const uint8_t *degrees=mode==MODE_PENT_MIN&&pool==EN_MODE_POOL[MODE_PENT_MIN]?pent_min:
        mode==MODE_PENT_MAJ&&pool==EN_MODE_POOL[MODE_PENT_MAJ]?pent_maj:0;
    int steps[12],n=en_scale(pool,steps),best=100;
    for (int pc=0;pc<12;pc++) names[pc]=fallback[pc];
    if (degrees||n==7) for(int first=0;first<7;first++){
        int cost=0,flats=0,i;
        const char *spelled[7];
        for(i=0;i<n;i++){
            int letter=(first+(degrees?degrees[i]:i))%7;
            int delta=(root+steps[i]+12-natural[letter])%12;
            if(delta>1 && delta!=11) break;
            spelled[i]=letters[letter][delta==11?2:delta];
            if(delta)cost+=2;
            if(delta==11)flats=1;
        }
        if(i!=n)continue;
        if(spelled[0][0]!=preferred[0] || spelled[0][1]!=preferred[1])cost++;
        if(cost>=best)continue;
        best=cost;
        for(int pc=0;pc<12;pc++)names[pc]=flats?flat[pc]:sharp[pc];
        for(i=0;i<n;i++)names[(root+steps[i])%12]=spelled[i];
    }
    if(blues && !(pool&64))names[(root+6)%12]=flat[(root+6)%12];
    cached=key;
    return names;
}
static const char *const *song_spelling(void) { return spelling_for(sound_root()); }

static void ui_param_text(int p,int v,char *buf)
{
    if(p!=P_ROOT){en_param_text(p,v,buf);return;}
    const char *name=song_spelling()[sound_root()];
    while(*name)*buf++=*name++;
    *buf=0;
}
