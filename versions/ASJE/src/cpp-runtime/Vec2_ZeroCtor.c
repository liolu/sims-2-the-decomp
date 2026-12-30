#include "m2c.h"

/* Constructor of a 2D vector: sets x and y to zero. */
void Vec2_ZeroCtor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
}
