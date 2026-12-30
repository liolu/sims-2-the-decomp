/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* GX_SetGraphicsMode from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
extern u16 data_02138d24;
extern u16 data_02145f24;
extern u16 data_02138d24;
extern u16 data_02145f24;

/* Library function: sets the display mode, background mode and 2D/3D use of background 0 of the main screen. */
void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0_2d3d) {
    u32 cnt = (*(u32 *) ((REG_DISPCNT) | 0x0));

    data_02145f24 = dispMode;
    if (!data_02138d24) {
        dispMode = 0;
    }
    (*(u32 *) ((REG_DISPCNT) | 0x0)) = (cnt & ~0xf000f) | (dispMode << 16) | bgMode | (bg0_2d3d << 3);
    if (data_02145f24 == 0) {
        data_02138d24 = 0;
    }
}
