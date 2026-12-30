/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
} Ent;

typedef struct {
    Ent *tbl;
    u8 p4[0x32 - 4];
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
    u8 p0[8];
    u32 f8;
    u8 pC[4];
    u32 f10;
} Hdr;

typedef struct {
    u8 p0[0x20];
    s32 f20;
    u8 p24[4];
    s32 f28;
} Stream;

extern G *gMusicModule;
extern Pool gMusicPool;
extern s32 data_027e0004;
extern s32 data_021396ac;

void FS_ReadFile(Stream *s, void *dst, s32 n);
void FS_SeekFile(Stream *s, u32 pos, s32 whence);
void *Mem_AllocRaw(s32 size, s32 a, s32 b);
void Mem_Set(void *p, s32 v, s32 n);
void MIi_LockCard(void);
s32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);

/* Loads the sample headers (0x24 bytes each, indices from 1) and their 8 or 16-bit PCM data for the current
 * module; same arguments as the pattern loading. */
void Music_LoadSamples(Stream *file, Hdr *header, s32 useHeap) {
    u16 sampleIds[100];
    u32 fileOffset;
    Ent sampleData;
    s32 i;
    s32 savedPos;
    s32 byteSize;
    s32 romId;
    Ent *sample;
    u16 sampleId;

    FS_ReadFile(file, sampleIds, gMusicModule->count * 2);
    savedPos = file->f28 - file->f20;
    if (useHeap) {
        gMusicModule->tbl = Mem_AllocRaw((gMusicModule->count + 1) * 0x24, 3, 4);
        if (gMusicModule->tbl == 0 && (data_027e0004 & 0x40000000)) {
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
        gMusicModule->tbl = (Ent *) (gMusicPool.base + gMusicPool.used);
        gMusicPool.used += ((gMusicModule->count + 1) * 0x24 + 3) & ~3;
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
    Mem_Set(gMusicModule->tbl, 0, (gMusicModule->count + 1) * 0x24);
    for (i = 1; i < gMusicModule->count + 1; i++) {
        sample   = &gMusicModule->tbl[i];
        sampleId = sampleIds[i - 1];
        if (sampleId == 0xFFFF) {
            sample->f4 = 0;
            sample->f5 = 0;
            sample->f8 = 0;
            sample->f0 = 0;
            continue;
        }
        FS_SeekFile(file, header->f8 + sampleId * 4, 0);
        FS_ReadFile(file, &fileOffset, 4);
        FS_SeekFile(file, fileOffset, 0);
        FS_ReadFile(file, &sampleData, sizeof(Ent));
        sample->f4  = sampleData.f4;
        sample->f5  = sampleData.f5;
        sample->f6  = sampleData.f6;
        sample->f7  = sampleData.f7;
        sample->f8  = sampleData.f8;
        sample->fC  = sampleData.fC;
        sample->f10 = sampleData.f10;
        sample->f14 = sampleData.f14;
        sample->f18 = sampleData.f18;
        sample->f1C = sampleData.f1C;
        sample->f20 = sampleData.f20;
        sample->f21 = sampleData.f21;
        sample->f22 = sampleData.f22;
        sample->f23 = sampleData.f23;
        FS_SeekFile(file, header->f10 + *(u16 *) &sampleData.f0 * 4, 0);
        FS_ReadFile(file, &fileOffset, 4);
        FS_SeekFile(file, fileOffset, 0);
        if (sample->f5 & 2) {
            byteSize = ((sample->f8 + 1) * 2 + 3) & ~3;
            if (useHeap) {
                sample->f0 = (u32) Mem_AllocRaw(byteSize, 3, 4);
                if (sample->f0 == 0 && (data_027e0004 & 0x40000000)) {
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
                sample->f0 = (u32) (gMusicPool.base + gMusicPool.used);
                gMusicPool.used += (byteSize + 3) & ~3;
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
            FS_ReadFile(file, (void *) sample->f0, byteSize);
            sample->f0 = (sample->f0 >> 1) | 0x80000000;
        } else {
            byteSize = (sample->f8 + 4) & ~3;
            if (useHeap) {
                sample->f0 = (u32) Mem_AllocRaw(byteSize, 3, 4);
                if (sample->f0 == 0 && (data_027e0004 & 0x40000000)) {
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
                sample->f0 = (u32) (gMusicPool.base + gMusicPool.used);
                gMusicPool.used += (byteSize + 3) & ~3;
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
            FS_ReadFile(file, (void *) sample->f0, byteSize);
        }
    }
    FS_SeekFile(file, savedPos, 0);
}
