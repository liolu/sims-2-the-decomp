/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 p0[8];
    u8 f8;
    u8 p9[0x21 - 9];
    u8 a : 2;
    u8 b : 2;
    u8 c : 2;
    u8 p22[2];
} Ent;

typedef struct {
    u8 p0[0xa];
    u8 fa;
    u8 pb[0x11 - 0xb];
    u8 x : 2;
    u8 y : 2;
    u16 f12;
    u8 p14[0x20 - 0x14];
} Chan;

typedef struct {
    u8 p0[0x24];
    u16 f24;
    u8 p26;
    u8 b27;
    u8 b28;
    u8 b29;
    u8 p2a[5];
    u8 b2f;
    u8 p30[0xb];
    u8 b3b;
    Ent ent[64];
    Chan chan[32];
} G;

typedef struct {
    s32 cb;
    u8 *base;
    G *arr[3];
    u32 used;
    u32 size;
} Pool;

extern G *gMusicModule;
extern Pool gMusicPool;
extern u8 gSoundMixer[];
extern s32 data_027e0004;
extern s32 data_021392cc;

void Music_StopSlot(s32);
void Music_PauseSlot(s32);
void *Mem_AllocRaw(s32 size, s32 a, s32 b);
void MIi_LockCard(void);
s32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);
void Mem_Set(void *p, s32 v, s32 n);
void Music_LoadSong(u16 id, s32 useHeap);
void SoundMixer_SetVoiceCount(s32);
void SoundMixer_SetRate(s32);
void Music_UpdateTickLength(u8);
void Music_SeekSlot(s32, s8, u32);

static inline void InitEnt(u8 i) {
    if (i != 0xff) {
        Ent *e = &gMusicModule->ent[i];
        Mem_Set(e, 0, 0x24);
        e->f8 = 0xff;
        e->a  = 0;
        e->b  = 0;
        e->c  = 0;
    }
}

static inline void InitChan(u8 i) {
    if (i != 0xff) {
        Chan *c = &gMusicModule->chan[i];
        Mem_Set(c, 0, 0x20);
        c->fa  = 0xff;
        c->y   = 0;
        c->f12 = 0x400;
    }
}

/* Plays a song: player = player (0 music, 1 jingle that pauses the music, 2 ringtone), song = song, flags = flags
 * (1 = loop, 4 = heap). */
void Music_PlaySlot(s32 player, u16 song, u32 flags) {
    s32 onHeap;
    s32 i;
    s32 romId;

    onHeap = 0;
    if (player != 0) {
        flags |= 4;
    }
    if (flags & 4) {
        onHeap = 1;
    }
    switch (player) {
        case 0:
            Music_StopSlot(0);
            Music_StopSlot(1);
            break;
        case 1:
            Music_StopSlot(1);
            Music_PauseSlot(0);
            break;
        case 2:
            Music_StopSlot(2);
            break;
    }
    if (onHeap) {
        gMusicPool.arr[player] = Mem_AllocRaw(0x103c, 3, 4);
        if (gMusicPool.arr[player] == NULL && (data_027e0004 & 0x40000000)) {
            MIi_LockCard();
            romId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (romId != data_021392cc) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
    } else {
        gMusicPool.arr[player] = (G *) (gMusicPool.base + gMusicPool.used);
        gMusicPool.used += 0x103c;
        if (gMusicPool.used >= gMusicPool.size && (data_027e0004 & 0x40000000)) {
            MIi_LockCard();
            romId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (romId != data_021392cc) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
    }
    gMusicModule      = gMusicPool.arr[player];
    gMusicModule->b3b = player;
    for (i = 0; i < 64; i++) {
        InitEnt(i);
    }
    for (i = 0; i < 32; i++) {
        InitChan(i);
    }
    Music_LoadSong(song, onHeap);
    gMusicModule->b29 = flags;
    gMusicModule->b2f |= 0x80;
    if (player == 0) {
        if (gMusicModule->b27) {
            SoundMixer_SetVoiceCount(gMusicModule->b27);
        } else {
            SoundMixer_SetVoiceCount(gSoundMixer[0x11]);
        }
        if (gMusicModule->f24) {
            SoundMixer_SetRate(gMusicModule->f24);
        } else {
            SoundMixer_SetRate(0x8000);
        }
    }
    Music_UpdateTickLength(gMusicModule->b3b);
    Music_SeekSlot(gMusicModule->b3b, 0, 0);
    gMusicModule->b28 = 1;
}
