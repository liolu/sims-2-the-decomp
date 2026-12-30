#include "m2c.h"

typedef struct Func02018aa8Obj {
    u16 unk_00;
    u8 unk_02;
    s32 unk_04;
    s32 unk_08;
} Func02018aa8Obj;

/* Copies a set of controller parameters: animation, user data, end callback and type. */
void ControllerParams_Copy(void *dest, void *source) {
    Func02018aa8Obj *dst = (Func02018aa8Obj *) dest;
    Func02018aa8Obj *src = (Func02018aa8Obj *) source;

    dst->unk_00 = src->unk_00;
    dst->unk_02 = src->unk_02;
    dst->unk_04 = src->unk_04;
    dst->unk_08 = src->unk_08;
}
