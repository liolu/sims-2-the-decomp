#include "m2c.h"

typedef struct Func02015394Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func02015394Obj;

/* Zeroes the three components of an existing Vec3. */
void Vec3_Clear(void *vec) {
    Func02015394Obj *obj = (Func02015394Obj *) vec;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_08 = 0;
}
