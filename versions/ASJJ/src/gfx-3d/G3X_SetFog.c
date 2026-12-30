/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned short u16;
typedef int s32;
typedef volatile u16 vu16;
typedef s32 BOOL;

/* Enables fog with mode, slope and offset (fogMode to fogOffset) if enable is true, otherwise disables it. */
void G3X_SetFog(BOOL enable, s32 fogMode, s32 fogSlope, s32 fogOffset) {
    if (enable) {
        (*(vu16 *) REG_FOG_OFFSET) = fogOffset;
        (*(vu16 *) REG_DISP3DCNT)  = ((*(vu16 *) REG_DISP3DCNT) & ~0x3f40) | ((fogSlope << 8) | (fogMode << 6) | 0x80);
    } else {
        (*(vu16 *) REG_DISP3DCNT) &= (u16) ~0x3080;
    }
}
