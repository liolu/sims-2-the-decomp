#include "m2c.h"

/* Constructor of a character's bubble (actor+0x214): no image, inactive. */
void Bubble_Ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s16 *, 4) = 0;
}
