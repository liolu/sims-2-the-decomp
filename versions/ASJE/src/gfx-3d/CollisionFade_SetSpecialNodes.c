#include "m2c.h"

/* Records two scenery nodes (nodeA, nodeB) and a flag capFlag: their alpha is capped at 13 if the flag is set,
 * otherwise forced to 0. */
s32 CollisionFade_SetSpecialNodes(void *arg0, s8 nodeA, s8 nodeB, s8 capFlag) {
    M2C_FIELD(arg0, s8 *, 0xA) = nodeA;
    M2C_FIELD(arg0, s8 *, 0xB) = nodeB;
    M2C_FIELD(arg0, s8 *, 0xC) = capFlag;
    return 1;
}
