#include "m2c.h"

typedef struct Func0201863CObj {
    u8 unk_00[8];
    s32 unk_08;
} Func0201863CObj;

/* Returns field +8 of the object, probably the callback of the controller parameters. No known caller. */
s32 ControllerParams_GetCallback(void *params) {
    Func0201863CObj *obj = params;

    return obj->unk_08;
}
