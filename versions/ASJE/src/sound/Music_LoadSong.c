/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0;
    u8 p1;
    u8 f2;
    u8 f3;
    u8 p4[0x24 - 4];
} Ent;

typedef struct {
    u8 p0[8];
    void *f8;
    u8 pC[0x20 - 0xC];
    u16 id;
    u8 p22[2];
    u16 f24;
    u8 f26;
    u8 f27;
    u8 f28[4];
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 p34[4];
    u8 f38;
    u8 f39;
    u8 f3a;
    u8 p3b[5];
    Ent ent[64];
} G;

typedef struct {
    s32 f0;
    u8 *base;
    u8 p8[0xC];
    u32 used;
    u32 size;
} Pool;

typedef struct {
    u32 f0;
    u8 p4[0x28 - 4];
} Hdr;

typedef struct {
    u8 b[8];
    u16 h;
    u8 c;
    u8 d;
} Rec;

extern G *gMusicModule;
extern Pool gMusicPool;
extern u8 data_021423c4[];
extern s32 data_027e0004;
extern s32 data_021396ac;

void FS_ReadFile(void *s, void *dst, s32 n);
void FS_SeekFile(void *s, u32 pos, s32 whence);
void *Mem_AllocRaw(s32 size, s32 a, s32 b);
void MIi_LockCard(void);
s32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);
void Music_LoadInstruments(void *s, Hdr *h, s32 useHeap);
void Music_LoadSamples(void *s, Hdr *h, s32 useHeap);
void Music_LoadPatterns(void *s, Hdr *h, s32 useHeap);

/* Loads song id of SoundData.rom into the current module: tempo, speed, channels (64 at most), order list,
 * instruments, samples and patterns; useHeap = allocate on the heap. */
void Music_LoadSong(u16 id, s32 useHeap) {
    Hdr header;
    Rec songData;
    u8 a[64];
    u8 b[64];
    u32 fileOffset;
    s32 i;
    s32 romId;

    gMusicModule->id = id;
    FS_SeekFile(data_021423c4, 0, 0);
    FS_ReadFile(data_021423c4, &header, 0x28);
    FS_SeekFile(data_021423c4, header.f0 + id * 4, 0);
    FS_ReadFile(data_021423c4, &fileOffset, 4);
    FS_SeekFile(data_021423c4, fileOffset, 0);
    FS_ReadFile(data_021423c4, &songData, 0xC);
    gMusicModule->f2c = songData.b[0];
    gMusicModule->f2d = songData.b[1];
    gMusicModule->f2e = songData.b[2];
    gMusicModule->f2f = songData.b[3];
    gMusicModule->f30 = songData.b[4];
    gMusicModule->f31 = songData.b[5];
    gMusicModule->f32 = songData.b[6];
    gMusicModule->f33 = songData.b[7];
    gMusicModule->f24 = songData.h;
    gMusicModule->f26 = songData.c;
    gMusicModule->f27 = songData.d;
    gMusicModule->f38 = 0x80;
    gMusicModule->f3a = 0;
    gMusicModule->f39 = 0;
    if (gMusicModule->f31 > 100) {
        gMusicModule->f31 = 100;
    }
    if (gMusicModule->f32 > 100) {
        gMusicModule->f32 = 100;
    }
    if (gMusicModule->f26 > 64) {
        gMusicModule->f26 = 64;
    }
    FS_ReadFile(data_021423c4, a, gMusicModule->f26);
    FS_ReadFile(data_021423c4, b, gMusicModule->f26);
    for (i = 0; i < gMusicModule->f26; i++) {
        gMusicModule->ent[i].f2 = a[i];
        gMusicModule->ent[i].f3 = b[i];
    }
    if (useHeap) {
        gMusicModule->f8 = Mem_AllocRaw(gMusicModule->f30, 3, 4);
        if (gMusicModule->f8 == 0 && (data_027e0004 & 0x40000000)) {
            MIi_LockCard();
            romId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (romId != data_021396ac) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
    } else {
        gMusicModule->f8 = gMusicPool.base + gMusicPool.used;
        gMusicPool.used += (gMusicModule->f30 + 3) & ~3;
        if (gMusicPool.used >= gMusicPool.size && (data_027e0004 & 0x40000000)) {
            MIi_LockCard();
            romId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (romId != data_021396ac) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
    }
    FS_ReadFile(data_021423c4, gMusicModule->f8, gMusicModule->f30);
    Music_LoadInstruments(data_021423c4, &header, useHeap);
    Music_LoadSamples(data_021423c4, &header, useHeap);
    Music_LoadPatterns(data_021423c4, &header, useHeap);
    if (data_027e0004 & 0x40000000) {
        MIi_LockCard();
        romId = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (romId != data_021396ac) {
            Card_ShowRemovedScreen();
            for (;;) {
            }
        }
    }
}
