/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Engine02139438 {
    s32 unk0;
    u8 unk4[0x1D4];
} Engine02139438;

extern s32 gScreen;
extern Engine02139438 gBgLayers[];
void GX_SetGraphicsMode(u32, u32, u32);
void GXS_SetGraphicsMode(s32);

/* At startup, sets both screens to video mode 0 and clears the background state flags. */
void Bg_Init(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (gScreen == 0) {
            GX_SetGraphicsMode(1, 0, 1);
        } else {
            GXS_SetGraphicsMode(0);
        }
        gBgLayers[gScreen].unk0 = 0;
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
    }
}
