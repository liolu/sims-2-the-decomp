/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func020289E0Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    u8 unk_28;
    u8 unk_29;
} Func020289E0Obj;

typedef struct Func020289E0Params {
    u8 unk_00[0x10];
    u8 unk_10;
    u8 unk_11;
} Func020289E0Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the room script controller (type 0x30): copies the actor group to spawn (+0x10) and the script to run
 * (+0x11). */
void CRunScriptController_SetParams(s32 controllerAddr, s32 paramsAddr) {
    Func020289E0Obj *obj       = (Func020289E0Obj *) controllerAddr;
    Func020289E0Params *params = (Func020289E0Params *) paramsAddr;

    ControllerParams_Copy((s32) obj->unk_18, paramsAddr);
    obj->unk_28 = params->unk_10;
    obj->unk_29 = params->unk_11;
}
