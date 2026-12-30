/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Bg_PerspectiveUpdateTarget();

/* Sets the view distance (+0x14) of the perspective background to spC and recomputes the target point. */
void Bg_SetPerspectiveDistance(void *view, volatile s32 spC, s32 a2, s32 a3) {
    M2C_FIELD(view, s32 *, 0x14) = spC;
    Bg_PerspectiveUpdateTarget();
}
