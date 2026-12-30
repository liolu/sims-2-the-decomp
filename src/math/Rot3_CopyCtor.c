/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0202a408Fx {
    u32 v;
} Func0202a408Fx;

typedef struct Func0202a408Vec {
    Func0202a408Fx x;
    Func0202a408Fx y;
    Func0202a408Fx z;
} Func0202a408Vec;

static inline u32 Func0202a408Get(Func0202a408Fx b) {
    return b.v;
}

/* Copy constructor of a rotation of three Fx32 angles: copies src into dest; used for the rotation field of
 * transforms. */
void Rot3_CopyCtor(Func0202a408Vec *dest, Func0202a408Vec *src) {
    dest->x.v = Func0202a408Get(src->x);
    dest->y.v = Func0202a408Get(src->y);
    dest->z.v = Func0202a408Get(src->z);
}
