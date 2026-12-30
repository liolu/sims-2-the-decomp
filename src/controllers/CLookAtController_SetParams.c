/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02019758Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
} Func02019758Obj;

typedef struct Func02019758Params {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02019758Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the look-at controller (type 4): copies the actor to look at (+0x10) into the controller (+0x28). */
void CLookAtController_SetParams(s32 arg0, s32 arg1) {
    Func02019758Obj *obj       = (Func02019758Obj *) arg0;
    Func02019758Params *params = (Func02019758Params *) arg1;

    ControllerParams_Copy((s32) obj->unk_18, arg1);
    obj->unk_28 = params->unk_10;
}
