#include "m2c.h"

/* Library function: initializes a list whose link is at offset linkOffset of the objects. */
void NNS_FndInitList(void *list, s16 linkOffset) {
    M2C_FIELD(list, s32 *, 0)   = 0;
    M2C_FIELD(list, s32 *, 4)   = 0;
    M2C_FIELD(list, s16 *, 8)   = 0;
    M2C_FIELD(list, s16 *, 0xA) = linkOffset;
}
