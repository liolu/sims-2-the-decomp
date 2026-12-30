/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02026dd8Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
} Func02026dd8Obj;

typedef struct Func02026dd8Params {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02026dd8Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the high five controller (type 0xB): copies the partner actor (+0x10) into the controller (+0x28). */
void CHighFiveController_SetParams(s32 self, s32 source) {
    Func02026dd8Obj *obj       = (Func02026dd8Obj *) self;
    Func02026dd8Params *params = (Func02026dd8Params *) source;

    ControllerParams_Copy((s32) obj->unk_18, source);
    obj->unk_28 = params->unk_10;
}
