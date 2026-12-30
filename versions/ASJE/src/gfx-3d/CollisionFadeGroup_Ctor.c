#include "m2c.h"

/* Initialises a scenery node group: alpha 31 (opaque), no node. */
void CollisionFadeGroup_Ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0x1F;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 0;
}
