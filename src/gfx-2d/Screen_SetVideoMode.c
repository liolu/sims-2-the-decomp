/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK GXS_SetGraphicsMode();
M2C_UNK GX_SetGraphicsMode(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 gScreen;

/* Sets video mode bgMode of the current screen; a non-zero use3d enables 3D on the main screen. */
void Screen_SetVideoMode(M2C_UNK bgMode, s32 use3d) {
    M2C_UNK bg0As3d;

    if (gScreen == 0) {
        if (use3d != 0) {
            bg0As3d = 1;
        } else {
            bg0As3d = 0;
        }
        GX_SetGraphicsMode(1, bgMode, bg0As3d);
        return;
    }
    GXS_SetGraphicsMode();
}
