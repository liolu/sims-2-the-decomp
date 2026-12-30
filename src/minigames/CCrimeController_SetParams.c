/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02036390Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
} Func02036390Obj;

typedef struct Func02036390Params {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02036390Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters and keeps at +0x28 the CCrimeMGMenu block that exchanges the buttons with the
 * controller. */
void CCrimeController_SetParams(s32 arg0, s32 arg1) {
    Func02036390Obj *obj       = (Func02036390Obj *) arg0;
    Func02036390Params *params = (Func02036390Params *) arg1;

    ControllerParams_Copy((s32) obj->unk_18, arg1);
    obj->unk_28 = params->unk_10;
}
