/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func020195E4Params {
    u8 unk_00[0xC]; /* copied by ControllerParams_Copy */
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14;
} Func020195E4Params;

typedef struct Func020195E4Obj {
    u8 unk_00[0x18];
    Func020195E4Params unk_18;
} Func020195E4Obj;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the actor removal controller (type 0x1E): copies the actor to remove (+0x10, 0 = itself) and the flag
 * to remove it from the room table (+0x14). */
void CKillController_SetParams(s32 arg0, s32 arg1) {
    Func020195E4Obj *obj       = (Func020195E4Obj *) arg0;
    Func020195E4Params *params = (Func020195E4Params *) arg1;

    ControllerParams_Copy((s32) &obj->unk_18, (s32) params);
    obj->unk_18.unk_10 = params->unk_10;
    obj->unk_18.unk_14 = params->unk_14;
}
