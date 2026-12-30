#include "m2c.h"

M2C_UNK NNS_FndFreeToAllocator();

/* Frees an animation object back to its allocator. */
void NNS_G3dFreeAnmObj(void) {
    NNS_FndFreeToAllocator();
}
