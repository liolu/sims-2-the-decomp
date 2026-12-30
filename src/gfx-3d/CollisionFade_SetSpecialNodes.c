#include "m2c.h"

typedef struct Func020B8A9CObj {
    u8 unk_00[0xA];
    s8 unk_0A;
    s8 unk_0B;
    s8 unk_0C;
} Func020B8A9CObj;

/* Records two scenery nodes (nodeA, nodeB) and a flag capFlag: their alpha is capped at 13 if the flag is set,
 * otherwise forced to 0. */
s32 CollisionFade_SetSpecialNodes(void *arg0, s8 nodeA, s8 nodeB, s8 capFlag) {
    Func020B8A9CObj *fade = arg0;

    fade->unk_0A = nodeA;
    fade->unk_0B = nodeB;
    fade->unk_0C = capFlag;
    return 1;
}
