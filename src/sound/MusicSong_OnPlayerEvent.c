/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;
typedef struct {
    s32 a, b, c;
} S12;
typedef struct {
    u8 op;
    u8 arg;
} Cmd;

typedef struct {
    u16 cnt;
    u8 b2;
    P2 b3;
    u8 b5;
    s8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    T32 t;
} St;

typedef struct {
    u32 a;
    u8 b[4];
    u32 c[6];
    u8 d[4];
} A24;

typedef struct {
    u32 w[3];
} W3;

typedef struct {
    u8 a, b, c, d;
    u16 e;
    s8 f;
    u8 g, h, i, j, k;
    void *l;
    void *m;
    W3 n;
} B20;

typedef struct {
    St cur;
    St saved;
    A24 a24;
    B20 b20;
    void *pa0;
    void **tbl;
    Cmd *base1;
    Cmd *base2;
    Cmd *cur1;
    Cmd *cur2;
    s32 n1;
    s32 n2;
} Snd;

typedef struct {
    u8 p0[0x24];
    A24 a24;
} X0;

typedef struct {
    u8 p0[0xa0];
    B20 b20;
} X4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 p2[0x20];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    X0 *p0;
    X4 *p4;
    u8 p8[0xc];
    u8 *p14;
    u8 p18[0xa];
    u16 f22;
    u8 p24[4];
    u8 b28;
    u8 p29[0x12];
    u8 b3b;
    C ch[3];
} G;

extern G *gMusicModule;
extern Snd *data_0213e6f8[3];
extern volatile u8 gSound[];

void Music_CutModuleVoices(void);
void Music_FadeSlotVolume(s32, s32, s32, s32);
void MusicSong_ApplyTrackMask(Snd *);
void SoundFilter_MakeNone(S12 *);
void Sound_SetOutputFilter(S12);
void SoundFilter_MakeParams(S12 *, s32, s32, s32, s32);
void Music_SetSlotTempo(s32, u32);
void MusicSong_RunMixerCommands(Cmd *, Snd *, void **, s32);
void Music_TriggerChannel(u8, s32);
void MusicSong_RunKeyboardCommands(Cmd *, Snd *);
void Mem_DeleteArray(void *);
void Mem_Delete(void *);
void SoundMixer_SetFilter(S12);
void Music_SetCallback(s32);
void SoundMixer_SetVoiceCount(s32);
void Music_OnPlayerEvent(s32, s32, s32);

/* Player callback during a player's song or ringtone: on each marker, replays the recorded commands; on stop
 * (event 6), restores the module and frees everything. */
void MusicSong_OnPlayerEvent(s32 event, s32 value, s32 newRow) {
    S12 v;
    S12 v2;
    S12 r2;
    S12 r;
    G *g;
    u32 playerIndex;
    Cmd *mixerEnd;
    Cmd *keysEnd;
    s32 restarted;
    s32 i;
    Snd *song;

    g           = gMusicModule;
    playerIndex = g->b3b;
    song        = data_0213e6f8[playerIndex];
    if (song == 0) {
        goto end;
    }
    if (event == 4) {
        mixerEnd  = song->base1 + song->n1;
        keysEnd   = song->base2 + song->n2;
        restarted = 0;
        if (newRow != 0) {
            g->f22++;
            song->cur.cnt--;
            if (song->cur.cnt == 0) {
                if ((song->cur1 == 0 || song->cur1 >= mixerEnd) && (song->cur2 == 0 || song->cur2 >= keysEnd)) {
                    u32 type;
                    s32 val;
                    if (gMusicModule->b3b == 2) {
                        Music_CutModuleVoices();
                        gMusicModule->b28 = 0;
                        Music_FadeSlotVolume(0, 0xff, 0x80, 4);
                        return;
                    }
                    song->cur1    = song->base1;
                    song->cur2    = song->base2;
                    song->cur.cnt = song->saved.cnt;
                    song->cur.b2  = song->saved.b2;
                    song->cur.b3  = song->saved.b3;
                    song->cur.b5  = song->saved.b5;
                    song->cur.b6  = song->saved.b6;
                    song->cur.b7  = song->saved.b7;
                    song->cur.b8  = song->saved.b8;
                    song->cur.b9  = song->saved.b9;
                    song->cur.ba  = song->saved.ba;
                    song->cur.bb  = song->saved.bb;
                    song->cur.bc  = song->saved.bc;
                    song->cur.bd  = song->saved.bd;
                    song->cur.t   = song->saved.t;
                    MusicSong_ApplyTrackMask(song);
                    if (song->cur.ba < 13) {
                        val  = song->cur.ba * song->cur.ba * 0x2c + 0x200;
                        type = 3;
                        goto play;
                    }
                    if (song->cur.ba > 13) {
                        val  = (song->cur.ba - 12) * 100;
                        type = 4;
                        goto play;
                    }
                    SoundFilter_MakeNone(&r2);
                    Sound_SetOutputFilter(r2);
                    goto after;
                play:
                    SoundFilter_MakeParams(&r, type, 0x8000, val, song->cur.bb + 1);
                    Sound_SetOutputFilter(r);
                after:
                    Music_SetSlotTempo(gMusicModule->b3b, song->cur.bc);
                    restarted = 1;
                }
                g = gMusicModule;
                if (g->b3b == 2) {
                    *(void **) &g->p14 = song->tbl[4];
                } else {
                    *(void **) &g->p14 = song->tbl[song->cur.bd << 1];
                }
                song->cur.cnt = *gMusicModule->p14 + 1;
                gMusicModule->p14++;
            }
            if (song->cur1 != 0 && song->cur1 < mixerEnd && !restarted) {
                MusicSong_RunMixerCommands(song->cur1, song, song->tbl, 1);
                while ((song->cur1++)->op != 10) {
                }
                if (song->cur2 >= keysEnd) {
                    for (i = 0; i < 3; i++) {
                        C *ch   = &gMusicModule->ch[i];
                        ch->f0  = 0x7f;
                        ch->f1  = 0;
                        ch->f22 = 1;
                        Music_TriggerChannel(i, 0);
                    }
                }
            }
        }
        if (song->cur2 != 0 && song->cur2 < keysEnd && !restarted) {
            MusicSong_RunKeyboardCommands(song->cur2, song);
            while ((song->cur2++)->op != 10) {
            }
        }
    } else if (event == 6) {
        s32 othersActive = 0;
        s32 i;
        for (i = 0; i < 3; i++) {
            if (i != playerIndex && data_0213e6f8[i] != 0) {
                othersActive = 1;
            }
        }
        if (playerIndex == 2) {
            void **tbl;
            s32 j;
            Mem_DeleteArray(song->base2);
            tbl = song->tbl;
            for (j = 0; j < 5; j++) {
                if (tbl[j] != 0) {
                    Mem_Delete(tbl[j]);
                }
            }
            Mem_DeleteArray(tbl);
            Mem_Delete(data_0213e6f8[gMusicModule->b3b]);
            data_0213e6f8[gMusicModule->b3b] = 0;
            if (!othersActive) {
                SoundFilter_MakeNone(&v);
                SoundMixer_SetFilter(v);
                Music_SetCallback((s32) Music_OnPlayerEvent);
            }
        } else {
            void **tbl;
            s32 j;
            A24 *d;
            B20 *e;
            Mem_DeleteArray(song->pa0);
            Mem_DeleteArray(gMusicModule->p4->b20.l);
            Mem_DeleteArray(gMusicModule->p4->b20.m);
            d       = &gMusicModule->p0->a24;
            d->a    = song->a24.a;
            d->b[0] = song->a24.b[0];
            d->b[1] = song->a24.b[1];
            d->b[2] = song->a24.b[2];
            d->b[3] = song->a24.b[3];
            d->c[0] = song->a24.c[0];
            d->c[1] = song->a24.c[1];
            d->c[2] = song->a24.c[2];
            d->c[3] = song->a24.c[3];
            d->c[4] = song->a24.c[4];
            d->c[5] = song->a24.c[5];
            d->d[0] = song->a24.d[0];
            d->d[1] = song->a24.d[1];
            d->d[2] = song->a24.d[2];
            d->d[3] = song->a24.d[3];
            e       = &gMusicModule->p4->b20;
            e->a    = song->b20.a;
            e->b    = song->b20.b;
            e->c    = song->b20.c;
            e->d    = song->b20.d;
            e->e    = song->b20.e;
            e->f    = song->b20.f;
            e->g    = song->b20.g;
            e->h    = song->b20.h;
            e->i    = song->b20.i;
            e->j    = song->b20.j;
            e->k    = song->b20.k;
            e->l    = song->b20.l;
            e->m    = song->b20.m;
            e->n    = song->b20.n;
            Mem_DeleteArray(song->base1);
            Mem_DeleteArray(song->base2);
            tbl = song->tbl;
            for (j = 0; j < 5; j++) {
                if (tbl[j] != 0) {
                    Mem_Delete(tbl[j]);
                }
            }
            Mem_DeleteArray(tbl);
            Mem_Delete(data_0213e6f8[gMusicModule->b3b]);
            data_0213e6f8[gMusicModule->b3b] = 0;
            if (!othersActive) {
                SoundMixer_SetVoiceCount(0x10);
                gSound[9] = 0x10;
                SoundFilter_MakeNone(&v2);
                SoundMixer_SetFilter(v2);
                Music_SetCallback((s32) Music_OnPlayerEvent);
            }
        }
    }
end:
    Music_OnPlayerEvent(event, value, newRow);
}
