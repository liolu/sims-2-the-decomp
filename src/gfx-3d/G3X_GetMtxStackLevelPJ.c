/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;
extern s32 G3X_GetMtxStackLevelPJ(s32 *level);

/* Reads the projection matrix stack level into level; returns -1 while the stack is busy. */
s32 G3X_GetMtxStackLevelPJ(s32 *level) {
    if ((*(vu32 *) REG_GXSTAT) & 0x4000) {
        return -1;
    }
    *level = ((*(vu32 *) REG_GXSTAT) & 0x2000) >> 13;
    return 0;
}
