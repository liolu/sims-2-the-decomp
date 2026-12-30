/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u16 *f0;
    s8 *f4;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 pe[2];
} Sub;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    s8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    void *subA;
    void *subB;
    Sub *sub[3];
} Ent;

typedef struct {
    u8 p0[4];
    Ent *tbl;
    u8 p8[0x31 - 8];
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
    u8 p0[4];
    u32 f4;
    u8 p8[0xC];
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
} Hdr;

typedef struct {
    u8 p0[0x20];
    s32 f20;
    u8 p24[4];
    s32 f28;
} Stream;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    s8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u16 a;
    u16 b;
    u16 c[3];
} Rec;

typedef struct {
    u8 b[6];
    u16 h1;
    u16 h2;
} Rec2;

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

/* Loads the instruments of the current module (0x20 bytes each): 0x78-note tables and samples, plus three
 * envelopes (volume, panning, pitch), sharing identical data. */
void Music_LoadInstruments(Stream *file, Hdr *header, s32 useHeap) {
    u32 fileOffset;
    Rec instrData;
    Rec2 envData;
    u16 instrIds[100];
    u16 noteTableIds[100];
    u16 sampleTableIds[100];
    u16 envIds[100][3];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 romId;
    Ent *instr;
    s32 envIndex;
    Sub *envelope;
    s32 savedPos;

    FS_ReadFile(file, instrIds, gMusicModule->count * 2);
    savedPos = file->f28 - file->f20;
    for (i = 0; i < 100; i++) {
        noteTableIds[i]   = 0xFFFF;
        sampleTableIds[i] = 0xFFFF;
        for (j = 0; j < 3; j++) {
            envIds[i][j] = 0xFFFF;
        }
    }
    if (useHeap) {
        gMusicModule->tbl = Mem_AllocRaw((gMusicModule->count + 1) * 0x20, 3, 4);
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
        gMusicPool.used += ((gMusicModule->count + 1) * 0x20 + 3) & ~3;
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
    Mem_Set(gMusicModule->tbl, 0, (gMusicModule->count + 1) * 0x20);
    for (i = 1; i < gMusicModule->count + 1; i++) {
        FS_SeekFile(file, header->f4 + instrIds[i - 1] * 4, 0);
        FS_ReadFile(file, &fileOffset, 4);
        FS_SeekFile(file, fileOffset, 0);
        FS_ReadFile(file, &instrData, 0x16);
        instr             = &gMusicModule->tbl[i];
        instr->f0         = instrData.f0;
        instr->f1         = instrData.f1;
        instr->f2         = instrData.f2;
        instr->f4         = instrData.f4;
        instr->f6         = instrData.f6;
        instr->f7         = instrData.f7;
        instr->f8         = instrData.f8;
        instr->f9         = instrData.f9;
        instr->fa         = instrData.fa;
        instr->fb         = instrData.fb;
        noteTableIds[i]   = instrData.a;
        sampleTableIds[i] = instrData.b;
        for (j = 0; j < 3; j++) {
            envIds[i][j] = instrData.c[j];
        }
        instr->subA = 0;
        for (k = i - 1; k >= 1; k--) {
            if (noteTableIds[i] == noteTableIds[k]) {
                instr->subA = gMusicModule->tbl[k].subA;
                break;
            }
        }
        if (instr->subA == 0) {
            instr->f3 |= 1;
            if (useHeap) {
                instr->subA = Mem_AllocRaw(0x78, 3, 4);
                if (instr->subA == 0 && (data_027e0004 & 0x40000000)) {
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
                instr->subA = gMusicPool.base + gMusicPool.used;
                gMusicPool.used += (0x78 + 3) & ~3;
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
            FS_SeekFile(file, header->f18 + noteTableIds[i] * 4, 0);
            FS_ReadFile(file, &fileOffset, 4);
            FS_SeekFile(file, fileOffset, 0);
            FS_ReadFile(file, instr->subA, 0x78);
        }
        instr->subB = 0;
        for (k = i - 1; k >= 1; k--) {
            if (sampleTableIds[i] == sampleTableIds[k]) {
                instr->subB = gMusicModule->tbl[k].subB;
                break;
            }
        }
        if (instr->subB == 0) {
            instr->f3 |= 2;
            if (useHeap) {
                instr->subB = Mem_AllocRaw(0x78, 3, 4);
                if (instr->subB == 0 && (data_027e0004 & 0x40000000)) {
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
                instr->subB = gMusicPool.base + gMusicPool.used;
                gMusicPool.used += (0x78 + 3) & ~3;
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
            FS_SeekFile(file, header->f1c + sampleTableIds[i] * 4, 0);
            FS_ReadFile(file, &fileOffset, 4);
            FS_SeekFile(file, fileOffset, 0);
            FS_ReadFile(file, instr->subB, 0x78);
        }
        for (envIndex = 2; envIndex >= 0; envIndex--) {
            instr->sub[envIndex] = 0;
            if (envIds[i][envIndex] == 0xFFFF) {
                continue;
            }
            for (k = i - 1; k >= 1; k--) {
                for (m = 2; m >= 0; m--) {
                    if (envIds[i][envIndex] == envIds[k][m]) {
                        instr->sub[envIndex] = gMusicModule->tbl[k].sub[m];
                        m                    = 0;
                        k                    = 0;
                    }
                }
            }
            if (instr->sub[envIndex] != 0) {
                continue;
            }
            instr->f3 |= 4 << envIndex;
            FS_SeekFile(file, header->f14 + envIds[i][envIndex] * 4, 0);
            FS_ReadFile(file, &fileOffset, 4);
            FS_SeekFile(file, fileOffset, 0);
            FS_ReadFile(file, &envData, 0xA);
            if (useHeap) {
                instr->sub[envIndex] = Mem_AllocRaw((envData.b[1] + 1) * 3 + 0x10, 3, 4);
                if (instr->sub[envIndex] == 0 && (data_027e0004 & 0x40000000)) {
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
                instr->sub[envIndex] = (Sub *) (gMusicPool.base + gMusicPool.used);
                gMusicPool.used += ((envData.b[1] + 1) * 3 + 0x10 + 3) & ~3;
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
            envelope     = instr->sub[envIndex];
            envelope->f8 = envData.b[0];
            envelope->f9 = envData.b[1];
            envelope->fa = envData.b[2];
            envelope->fb = envData.b[3];
            envelope->fc = envData.b[4];
            envelope->fd = envData.b[5];
            envelope->f0 = (u16 *) ((u8 *) envelope + 0x10);
            envelope->f4 = (s8 *) (envelope->f0 + envelope->f9) + 2;
            FS_SeekFile(file, header->f20 + envData.h1 * 4, 0);
            FS_ReadFile(file, &fileOffset, 4);
            FS_SeekFile(file, fileOffset, 0);
            FS_ReadFile(file, envelope->f0, envelope->f9 * 2);
            envelope->f0[envelope->f9] = envelope->f0[envelope->f9 - 1] + 1;
            FS_SeekFile(file, header->f24 + envData.h2 * 4, 0);
            FS_ReadFile(file, &fileOffset, 4);
            FS_SeekFile(file, fileOffset, 0);
            FS_ReadFile(file, envelope->f4, envelope->f9);
            envelope->f4[envelope->f9] = envelope->f4[envelope->f9 - 1];
        }
    }
    FS_SeekFile(file, savedPos, 0);
}
