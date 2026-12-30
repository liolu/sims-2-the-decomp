#include "m2c.h"

typedef struct Func02015338Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func02015338Obj;

/* Fills a Vec3 with the three Fx32 components received: xValue = x, yValue = y, zValue = z. */
void Vec3_Set(void *vec, s32 *xValue, s32 *yValue, s32 *zValue) {
    Func02015338Obj *obj = (Func02015338Obj *) vec;

    obj->unk_00 = *xValue;
    obj->unk_04 = *yValue;
    obj->unk_08 = *zValue;
}
