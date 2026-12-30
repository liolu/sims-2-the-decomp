/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020300C0Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func020300C0Obj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the parameters of controller 59 (wall panel); field +0x10, the menu to open, is set to 0. */
void *CStatPanelControllerParams_Ctor(void *params) {
    Func020300C0Obj *obj = params;

    ControllerParams_Ctor();
    ControllerParams_SetType(obj, 0x3B);
    obj->unk_10 = 0;
    return obj;
}
