#include "m2c.h"

/* Initializes an empty animation slot: no object, file number 0xFFFF. */
void ModelAnimSlot_Ctor(void *slot) {
    *(s32 *) slot              = 0;
    *(u16 *) ((u8 *) slot + 4) = 0xFFFF;
}
