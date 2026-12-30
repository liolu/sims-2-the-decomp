/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func0202c23cObj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
} Func0202c23cObj;

typedef struct Func0202c23cParams {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0202c23cParams;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Copies the common parameters and stores at +0x28 the id of the object to pocket (parameter +0x10). */
void CPocketableObjectController_SetParams(s32 selfAddr, s32 srcAddr) {
    Func0202c23cObj *obj       = (Func0202c23cObj *) selfAddr;
    Func0202c23cParams *params = (Func0202c23cParams *) srcAddr;

    ControllerParams_Copy((s32) obj->unk_18, srcAddr);
    obj->unk_28 = params->unk_10;
}
