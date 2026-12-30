/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02034E08Params {
    u8 unk_00[0xC]; /* copied by ControllerParams_Copy */
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14[4];
    u8 unk_18;
} Func02034E08Params;

typedef struct Func02034E08Obj {
    u8 unk_00[0x18];
    Func02034E08Params unk_18;
} Func02034E08Obj;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters, the wanted outfit (+0x10, stored at +0x28) and the effect flag (+0x18, stored at
 * +0x30). */
void CClothingController_SetParams(s32 selfAddr, s32 srcAddr) {
    Func02034E08Obj *obj       = (Func02034E08Obj *) selfAddr;
    Func02034E08Params *params = (Func02034E08Params *) srcAddr;

    ControllerParams_Copy((s32) &obj->unk_18, (s32) params);
    obj->unk_18.unk_10 = params->unk_10;
    obj->unk_18.unk_18 = params->unk_18;
}
