/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02028A90Obj {
    u8 unk_00[0x10];
    s8 unk_10;
    s8 unk_11;
} Func02028A90Obj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CRunScriptController parameters: group (+0x10) and script (+0x11) set to 0. */
void *CRunScriptControllerParams_Ctor(void *paramsPtr) {
    Func02028A90Obj *obj = paramsPtr;

    ControllerParams_Ctor();
    ControllerParams_SetType(obj, 0x30);
    obj->unk_10 = 0;
    obj->unk_11 = 0;
    return obj;
}
