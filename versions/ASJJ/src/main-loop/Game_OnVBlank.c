/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct OamMgr {
    u8 *cur;
    u8 *disp;
    u8 bufA[0x800];
    u8 bufB[0x800];
    u8 pad[0x321];
    u8 n;
    u8 pad2[2];
} OamMgr;

typedef struct Slot {
    s32 arg;
    s32 flag;
} Slot;

typedef struct Sys {
    void (*cb)(void);
    s32 f4;
    s32 f8;
    Slot slot[2];
    s32 frame;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 toggle;
    u8 dirty[2];
    u8 frames;
    u8 cnt;
    u8 fps;
} Sys;

typedef struct Xfer {
    void *src;
    void *dst;
    u16 size;
    u8 x;
    u8 type;
} Xfer;

void NNS_GfdDoVramTransfer(void);
void Mem_DmaCopy(s32 dma, void *src, void *dst, u32 size, s32 x);
void Palette_FlushObjQueue(void);
void Bg_ApplyRegisters(void);
void Palette_UploadEffects(void);
void *Mem_Copy(void *dst, void *src, u32 size);
void IVBlankProcess_RunAll(void *);
void Sound_OnVBlank(void);

extern s32 gScreen;
/* HW_DTCM: linker symbol at the DTCM start (a separate pool word from gScreen) */
extern void DTCM_DATA_START(void);
extern s32 data_027e0004;
extern Sys *gPendingDisplay;
extern OamMgr gOam[];
extern void (*data_021313c0[])(s32);
extern u8 gVBlankProcesses;
extern s32 data_02139a20;
extern Xfer data_02139a24[];

/* VBlank interrupt: counts frames and frames per second, sends textures, OAM, backgrounds and palettes, runs the
 * IVBlankProcess tasks and starts the sound mixing. */
void Game_OnVBlank(void) {
    s32 savedScreen;
    s32 i;
    s32 j;
    Xfer *transfer;
    OamMgr *oam;

    savedScreen = gScreen;
    *(volatile u32 *) ((u32) DTCM_DATA_START + 0x3FF8) |= 1; /* OS_SetIrqCheckFlag(V_BLANK) */
    gPendingDisplay->frame++;
    gPendingDisplay->toggle ^= 1;
    gPendingDisplay->frames++;
    if (gPendingDisplay->frames >= 60) {
        gPendingDisplay->fps    = gPendingDisplay->cnt;
        gPendingDisplay->cnt    = 0;
        gPendingDisplay->frames = gPendingDisplay->cnt;
    }
    if ((data_027e0004 & 0x200) != 0x200) {
        NNS_GfdDoVramTransfer();
    }
    for (i = 0; i < 2; i++) {
        gScreen = i;
        if (gPendingDisplay->dirty[i]) {
            oam = &gOam[i];
            if (oam->disp == oam->bufA) {
                Mem_DmaCopy(0, oam->bufB + (gPendingDisplay->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            } else {
                Mem_DmaCopy(0, oam->bufA + (gPendingDisplay->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            }
            gOam[gScreen].n = 0;
            Palette_FlushObjQueue();
            gOam[gScreen].disp = gOam[gScreen].cur;
            if (gOam[gScreen].cur == gOam[gScreen].bufA) {
                gOam[gScreen].cur = gOam[gScreen].bufB;
            } else {
                gOam[gScreen].cur = gOam[gScreen].bufA;
            }
        } else {
            oam = &gOam[i];
            if (oam->disp == oam->bufA) {
                Mem_DmaCopy(0, oam->bufA + (gPendingDisplay->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            } else {
                Mem_DmaCopy(0, oam->bufB + (gPendingDisplay->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            }
        }
    }
    if (gPendingDisplay->cb != 0) {
        gPendingDisplay->cb();
    }
    for (j = 0; j < 2; j++) {
        gScreen = j;
        Bg_ApplyRegisters();
        Palette_UploadEffects();
        if (gPendingDisplay->slot[j].flag != 0) {
            gPendingDisplay->slot[j].flag = 0;
            data_021313c0[j](gPendingDisplay->slot[j].arg);
        }
        if (gPendingDisplay->dirty[j]) {
            gPendingDisplay->dirty[j] = 0;
        }
    }
    gScreen = savedScreen;
    IVBlankProcess_RunAll(&gVBlankProcesses);
    while (data_02139a20 != 0) {
        transfer = &data_02139a24[--data_02139a20];
        if (transfer->type == 4) {
            Mem_Copy(transfer->dst, transfer->src, transfer->size);
        } else {
            Mem_DmaCopy(transfer->type, transfer->src, transfer->dst, transfer->size, transfer->x);
        }
    }
    Sound_OnVBlank();
}
