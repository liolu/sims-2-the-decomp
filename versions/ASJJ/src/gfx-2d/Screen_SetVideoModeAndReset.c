/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139534 {
    u8 unk0[0x2E];
    u16 unk2E;
    u8 unk30[0xA2 - 0x30];
    u16 unkA2;
    u8 unkA4[0x1D8 - 0xA4];
} Unk02139534;

extern Unk02139534 data_02139014[];
extern s32 gScreen;
void GX_SetGraphicsMode(s32, s32, s32);
void GXS_SetGraphicsMode(s32);
void Bg_ResetAllLayers(void);

/* Sets video mode bgMode without 3D, resets the zoom of layers 2 and 3 to 0x100 and reinitialises all layers. */
void Screen_SetVideoModeAndReset(s32 bgMode) {
    if (gScreen == 0) {
        GX_SetGraphicsMode(1, bgMode, 0);
    } else {
        GXS_SetGraphicsMode(bgMode);
    }
    data_02139014[gScreen].unk2E = 0x100;
    data_02139014[gScreen].unkA2 = 0x100;
    Bg_ResetAllLayers();
}
