/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02038A5CObj {
    u8 unk_00[0x10];
    s32 unk_10;
    s8 unk_14;
} Func02038A5CObj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes controller 32 parameters: null fridge actor (+0x10), mode (+0x14) = 2; 0 = meal, 1 = drink. */
void *CUseFridgeControllerParams_Ctor(void *params) {
    Func02038A5CObj *obj = params;

    ControllerParams_Ctor();
    ControllerParams_SetType(obj, 0x20);
    obj->unk_10 = 0;
    obj->unk_14 = 2;
    return obj;
}
