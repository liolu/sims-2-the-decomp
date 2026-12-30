/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

/* Sets the clear color (color), alpha (alpha), clear depth (depth), polygon id (polygonId) and fog bit (useFog). */
void G3X_SetClearColor(s32 color, s32 alpha, s16 depth, s32 polygonId, s32 useFog) {
    s32 value;

    value = color | (alpha << 0x10) | (polygonId << 0x18);
    if (useFog != 0) {
        value |= 0x8000;
    }
    *(s32 *) REG_CLEAR_COLOR = value;
    *(s16 *) REG_CLEAR_DEPTH = depth;
}
