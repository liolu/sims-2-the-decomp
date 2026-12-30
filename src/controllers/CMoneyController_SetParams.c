/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02027840Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
} Func02027840Obj;

typedef struct Func02027840Params {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02027840Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the money controller (type 0x4A): copies the amount in simoleons (+0x10, negative = expense) into the
 * controller (+0x28). */
void CMoneyController_SetParams(s32 arg0, s32 arg1) {
    Func02027840Obj *obj       = (Func02027840Obj *) arg0;
    Func02027840Params *params = (Func02027840Params *) arg1;

    ControllerParams_Copy((s32) obj->unk_18, arg1);
    obj->unk_28 = params->unk_10;
}
