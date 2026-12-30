#include "m2c.h"

/* Element constructor: CollisionFade_BuildGroups builds an array of these, 0x14 bytes each. */
typedef struct Func020B8C9CObj {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03[0x11];
} Func020B8C9CObj;

/* Initialises a scenery node group: alpha 31 (opaque), no node. */
void CollisionFadeGroup_Ctor(void *arg0) {
    Func020B8C9CObj *group = arg0;

    group->unk_00 = 0x1F;
    group->unk_01 = 0;
    group->unk_02 = 0;
}
