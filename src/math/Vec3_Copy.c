/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02085fa0Fx {
    s32 v;
} Func02085fa0Fx;

typedef struct Func02085fa0Vec {
    Func02085fa0Fx x;
    Func02085fa0Fx y;
    Func02085fa0Fx z;
} Func02085fa0Vec;

static inline s32 Func02085fa0Get(Func02085fa0Fx b) {
    return b.v;
}

/* Copies the three Fx32 components of the vector vector into dest. */
void Vec3_Copy(s32 *dest, s32 *vector) {
    Func02085fa0Vec *src = (Func02085fa0Vec *) vector;

    dest[0] = Func02085fa0Get(src->x);
    dest[1] = Func02085fa0Get(src->y);
    dest[2] = Func02085fa0Get(src->z);
}
