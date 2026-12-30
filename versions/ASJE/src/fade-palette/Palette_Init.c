/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Mem_AllocZeroed(s32, s32, s32);
void RomBin_Unload(void);
void Mem_Set(void *, s32, s32);
extern u8 data_021396b0[];
extern u8 data_021396b8[];
extern u8 data_021396c0[];
extern u8 gPalette[];
extern u8 data_021396f0[];
extern u8 data_021398b0[];
extern s32 gScreen;

typedef struct {
    s32 buf;
    s32 addr;
} Sub;

static inline void InitSub(Sub *s, s32 addr) {
    s->buf  = Mem_AllocZeroed(0x200, 3, 4);
    s->addr = addr;
}

/* Allocates for each screen the copies of the background and sprite palettes and clears all effects. */
void Palette_Init(void) {
    s32 i;
    s32 j;
    u8 *p;
    u32 k;
    u32 m;
    u8 *fade;
    s32 screen;
    s32 slotOffset;

    for (i = 0; i < 2; i++) {
        InitSub((Sub *) (gPalette + gScreen * 16), 0x5000000 + gScreen * 0x400);
        InitSub((Sub *) (gPalette + gScreen * 16 + 8), 0x5000200 + gScreen * 0x400);
        j = 0;
        p = data_021398b0 + gScreen * 0x120;
        do {
            *(u16 *) (p + 0x14) = 0xFFFF;
            p += 0x18;
            j++;
        } while (j < 12);
        *(s32 *) (data_021396b8 + gScreen * 4) = 0;
        for (m = 0; m < 12; m++) {
            Mem_Set(data_021396f0 + gScreen * 0x60 + m * 8, 0, 8);
        }
        screen                                = gScreen;
        *(s32 *) (data_021396b0 + screen * 4) = 0;
        k                                     = 0;
        slotOffset                            = 0;
        do {
            fade = data_021398b0 + screen * 0x120 + slotOffset;
            if (*(u16 *) (fade + 0x14) != 0xFFFF) {
                RomBin_Unload();
                *(u16 *) (fade + 0x14) = 0xFFFF;
            }
            Mem_Set(fade, 0, 0x18);
            *(u16 *) (fade + 0x14) = 0xFFFF;
            screen                 = gScreen;
            k += 1;
            if (*(s32 *) (data_021396b0 + screen * 4) != 0) {
                *(s32 *) (data_021396b0 + screen * 4) -= 1;
            }
            slotOffset += 0x18;
        } while (k < 12);
        *(s32 *) (data_021396c0 + screen * 4) = 0;
        if (screen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
    }
}
