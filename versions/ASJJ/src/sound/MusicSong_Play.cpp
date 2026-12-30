/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned long size_t;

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
    s32 pos;
    s32 size;
    u8 *buf;
} BitStreamView;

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
    u8 b0, b1, b2, b3;
    u32 c0, c1, c2, c3, c4, c5;
    u8 d0, d1, d2, d3;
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
    u8 *pa0;
    u8 **tbl;
    Cmd *base1;
    Cmd *base2;
    Cmd *cur1;
    Cmd *cur2;
    s32 n1;
    s32 n2;
    u8 id;
} Snd;

typedef struct {
    A24 a24;
    B20 b20;
} Pair;

typedef struct {
    Pair ch[2];
    u8 *data[2];
} Ins;

typedef struct {
    u8 p0[0x24];
    A24 a24;
} X0;

typedef struct {
    u8 p0[0xa0];
    B20 b20;
} X4;

typedef struct {
    u8 v;
    u8 pad[0x23];
} E;

typedef struct {
    X0 *p0;
    X4 *p4;
    u8 p8[0xc];
    u8 *p14;
    u8 p18[0xa];
    u16 f22;
    u8 p24[2];
    u8 b26;
    u8 p27[0x1b];
    E e[32];
} G;

typedef struct {
    u16 a, b;
} Seq;

extern "C" {
extern Snd *data_0213e220;
extern s32 gCardPages;
extern u8 gLoadSave[];
extern Seq data_021250b8[];
extern u8 gSound[];
extern G *gMusicPlayers[];
extern G *gMusicModule;

void MusicSong_OnPlayerEvent(s32, s32, s32);
void BitStream_Ctor(BitStreamView *);
void Music_StopAll(void);
void *Mem_New(s32, s32, s32);
void Mem_Set(void *, s32, s32);
s32 Card_GetPageSize(s32, s32, s32);
void BitStream_Alloc(BitStreamView *, s32, s32);
void *Mem_NewArray(s32, s32, s32);
void Card_ReadPage(s32, s32, s32, s32, void *, s32);
void Mem_Copy(void *, void *, u32);
void Sound_DecodeImaAdpcm(void *, void *, s32, s32);
s32 BitStream_ReadBits32(BitStreamView *, s32);
void MusicSong_DecodeMixer(BitStreamView *, Cmd *, s32 *, u8 *, Snd *);
void MusicSong_DecodeKeyboard(BitStreamView *, Cmd *, s32 *);
void BitStream_Free(BitStreamView *);
void Music_Play(s32);
void Sound_StopOutput(void);
void SoundMixer_SetVoiceCount(s32);
void SoundFilter_MakeNone(S12 *);
void Sound_SetOutputFilter(S12);
void SoundFilter_MakeParams(S12 *, s32, s32, s32, s32);
void MusicSong_InitInstrument(Ins *, s32);
void Music_SetSlotTempo(s32, u32);
void MusicSong_BuildPatterns(void *, s32);
void MusicSong_ApplyTrackMask(Snd *);
void Music_SetCallback(void (*)(s32, s32, s32));
void Sound_StartOutput(void);
void BitStream_Dtor(BitStreamView *);
void MusicSong_Play(s32 arg0, u8 *arg1);
}

inline void *operator new[](size_t size, s32 a, s32 b) {
    return Mem_NewArray(size, a, b);
}

/* Plays a player'song song: slot = card slot ("mus"and"snd" pages), or nonzero memoryData = data already in memory
 * (0x3E0 + 0x3FE0 bytes). */
void MusicSong_Play(s32 slot, u8 *memoryData) {
    u8 songId;
    BitStreamView bitStream;
    S12 r2;
    S12 r;
    Ins instruments;
    Snd *song;
    G *module;
    s32 i;
    s32 filterType;
    s32 cutoff;

    BitStream_Ctor(&bitStream);
    Music_StopAll();
    song          = (Snd *) Mem_New(0xc4, 3, 4);
    data_0213e220 = song;
    Mem_Set(song, 0, 0xc4);
    song->id = 0;
    BitStream_Alloc(&bitStream, Card_GetPageSize(gCardPages, 2, 1) * 8, 3);
    song->pa0 = new(3, 4) u8[Card_GetPageSize(gCardPages, 3, 1) * 2];
    if (memoryData == 0) {
        Card_ReadPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xa4), slot, bitStream.buf, 0);
        Card_ReadPage(gCardPages, 3, *(s32 *) (gLoadSave + 0xa4), slot, song->pa0 + 0x3fe0, 0);
    } else {
        Mem_Copy(bitStream.buf, memoryData, 0x3e0);
        Mem_Copy(song->pa0 + 0x3fe0, memoryData + 0x3e0, 0x3fe0);
    }
    Sound_DecodeImaAdpcm(song->pa0, song->pa0 + 0x3fe0, 0x7fc0, 0);
    bitStream.pos = 0x80;
    song->n1      = BitStream_ReadBits32(&bitStream, 0x10);
    bitStream.pos = bitStream.pos - 0x10;
    song->base1   = new(3, 4) Cmd[song->n1];
    MusicSong_DecodeMixer(&bitStream, song->base1, &song->n1, &songId, song);
    song->cur1    = song->base1;
    song->n2      = BitStream_ReadBits32(&bitStream, 0x10);
    bitStream.pos = bitStream.pos - 0x10;
    song->base2   = new(3, 4) Cmd[song->n2];
    MusicSong_DecodeKeyboard(&bitStream, song->base2, &song->n2);
    song->cur2 = song->base2;
    BitStream_Free(&bitStream);
    Music_Play(data_021250b8[songId].a);
    Sound_StopOutput();
    SoundMixer_SetVoiceCount(0x20);
    gSound[9] = 0x20;
    if (song->cur.ba < 13) {
        cutoff     = song->cur.ba * song->cur.ba * 0x2c + 0x200;
        filterType = 3;
        goto play;
    }
    if (song->cur.ba > 13) {
        cutoff     = (song->cur.ba - 12) * 100;
        filterType = 4;
        goto play;
    }
    SoundFilter_MakeNone(&r2);
    Sound_SetOutputFilter(r2);
    goto after;
play:
    SoundFilter_MakeParams(&r, filterType, 0x8000, cutoff, song->cur.bb + 1);
    Sound_SetOutputFilter(r);
after:
    module       = gMusicPlayers[song->id];
    gMusicModule = module;
    module->b26  = 0x40;
    for (i = 0; i < 32; i++) {
        ((u8 *) &song->cur.t)[i] = module->e[i].v;
    }
    song->a24 = module->p0->a24;
    song->b20 = module->p4->b20;
    /* one channel only: Ins has room for two */
    for (i = 0; i < 1; i++) {
        instruments.data[i] = song->pa0;
        MusicSong_InitInstrument(&instruments, i);
    }
    for (i = 0; i < 1; i++) {
        module->p0->a24 = instruments.ch[i].a24;
    }
    module->p4->b20 = instruments.ch[0].b20;
    Music_SetSlotTempo(song->id, song->cur.bc);
    song->saved = song->cur;
    MusicSong_BuildPatterns(&song->tbl, 0);
    module->p14   = song->tbl[song->cur.bd << 1];
    song->cur.cnt = *module->p14 + 1;
    module->p14++;
    module->f22 = 0x100;
    MusicSong_ApplyTrackMask(song);
    Music_SetCallback(MusicSong_OnPlayerEvent);
    Sound_StartOutput();
    BitStream_Dtor(&bitStream);
}
