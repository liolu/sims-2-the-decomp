#include "m2c.h"

typedef struct Func0206FA7CObj {
    s32 unk_00;
    s32 unk_04;
} Func0206FA7CObj;

/* Builds in arg0 a two component vector from the two fixed point numbers pointed to by xValue and yValue. */
void Vec2_SetFromFx(void *arg0, s32 *xValue, s32 *yValue) {
    Func0206FA7CObj *obj = (Func0206FA7CObj *) arg0;

    obj->unk_00 = *xValue;
    obj->unk_04 = *yValue;
}
