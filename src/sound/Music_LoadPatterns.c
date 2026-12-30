/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[0xC];
    void **tbl;
    s32 f10;
    u8 p14[0x33 - 0x14];
    u8 count;
} G;

typedef struct {
    s32 f0;
    u8 *base;
    u8 p8[0xC];
    u32 used;
    u32 size;
} Pool;

typedef struct {
    u8 p0[0xC];
    u8 *f0c;
} Hdr;

extern G *gMusicModule;
extern Pool gMusicPool;
extern s32 data_027e0004;
extern s32 data_021397ec;

void FS_ReadFile(void *s, void *dst, s32 n);
void FS_SeekFile(void *s, void *pos, s32 whence);
void *Mem_AllocRaw(s32 size, s32 a, s32 b);
void MIi_LockCard(void);
s32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);

/* Loads the patterns of the current module from SoundData.rom (file = file, header = header, useHeap = heap
 * instead of the reserve); the pointer table goes at +0xC. */
void Music_LoadPatterns(void *file, Hdr *header, s32 useHeap) {
    u16 patternIds[202];
    s32 patternSize;
    s32 fileOffset;
    s32 i;
    s32 romId;

    FS_ReadFile(file, patternIds, gMusicModule->count * 2);
    if (useHeap) {
        gMusicModule->tbl = Mem_AllocRaw(gMusicModule->count * 4, 3, 4);
        if (gMusicModule->tbl == 0 && (data_027e0004 & 0x40000000)) {
            MIi_LockCard();
            romId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (romId != data_021397ec) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
        gMusicModule->f10 = 0;
    } else {
        gMusicModule->tbl = (void **) (gMusicPool.base + gMusicPool.used);
        gMusicPool.used += gMusicModule->count * 4;
        if (gMusicPool.used >= gMusicPool.size && (data_027e0004 & 0x40000000)) {
            MIi_LockCard();
            romId = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (romId != data_021397ec) {
                Card_ShowRemovedScreen();
                for (;;) {
                }
            }
        }
    }
    for (i = 0; i < gMusicModule->count; i++) {
        FS_SeekFile(file, header->f0c + patternIds[i] * 4, 0);
        FS_ReadFile(file, &fileOffset, 4);
        FS_SeekFile(file, (void *) fileOffset, 0);
        FS_ReadFile(file, &patternSize, 4);
        if (useHeap) {
            gMusicModule->tbl[i] = Mem_AllocRaw(patternSize + 1, 3, 4);
            if (gMusicModule->tbl[i] == 0 && (data_027e0004 & 0x40000000)) {
                MIi_LockCard();
                romId = CARDi_ReadRomID();
                MIi_UnlockCard();
                if (romId != data_021397ec) {
                    Card_ShowRemovedScreen();
                    for (;;) {
                    }
                }
            }
        } else {
            gMusicModule->tbl[i] = gMusicPool.base + gMusicPool.used;
            gMusicPool.used += (patternSize + 4) & ~3;
            if (gMusicPool.used >= gMusicPool.size && (data_027e0004 & 0x40000000)) {
                MIi_LockCard();
                romId = CARDi_ReadRomID();
                MIi_UnlockCard();
                if (romId != data_021397ec) {
                    Card_ShowRemovedScreen();
                    for (;;) {
                    }
                }
            }
        }
        FS_ReadFile(file, gMusicModule->tbl[i], patternSize + 1);
    }
}
