/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020197ECObj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func020197ECObj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of the CLookAtController parameters: type 4 and null actor to look at (+0x10). */
void *CLookAtControllerParams_Ctor(void *arg0) {
    Func020197ECObj *obj = arg0;

    ControllerParams_Ctor();
    ControllerParams_SetType(obj, 4);
    obj->unk_10 = 0;
    return obj;
}
