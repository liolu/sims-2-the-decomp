/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func020389B8Params {
    u8 unk_00[0xC]; /* copied by ControllerParams_Copy */
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14;
} Func020389B8Params;

typedef struct Func020389B8Obj {
    u8 unk_00[0x18];
    Func020389B8Params unk_18;
} Func020389B8Obj;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters, the fridge actor (+0x10, stored at +0x28) and the meal or drink mode (+0x14,
 * stored at +0x2C). */
void CUseFridgeController_SetParams(s32 selfAddr, s32 srcAddr) {
    Func020389B8Obj *obj       = (Func020389B8Obj *) selfAddr;
    Func020389B8Params *params = (Func020389B8Params *) srcAddr;

    ControllerParams_Copy((s32) &obj->unk_18, (s32) params);
    obj->unk_18.unk_10 = params->unk_10;
    obj->unk_18.unk_14 = params->unk_14;
}
