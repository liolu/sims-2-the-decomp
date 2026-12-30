/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202C3A4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0202C3A4Obj;

void ControllerParams_SetType(void *, s32);
void ControllerParams_Ctor(void *);

/* Initializes controller 21 parameters (pocketable object); field +0x10, the object id, is set to 0. */
void *CPocketableObjectControllerParams_Ctor(void *params) {
    Func0202C3A4Obj *obj = params;

    ControllerParams_Ctor(obj);
    ControllerParams_SetType(obj, 0x15);
    obj->unk_10 = 0;
    return obj;
}
