#include "m2c.h"

typedef struct Func02047B98Obj {
    s32 unk_00;
    s32 unk_04;
} Func02047B98Obj;

/* Constructor of a 2D vector: sets x and y to zero. */
void Vec2_ZeroCtor(void *self) {
    Func02047B98Obj *obj = (Func02047B98Obj *) self;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
}
