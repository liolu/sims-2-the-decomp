/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020278D4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func020278D4Obj;

void ControllerParams_SetType(void *, s32);
void ControllerParams_Ctor(void *);

/* Constructor of the CMoneyController parameters: zero amount (+0x10). A negative value counts as an expense. */
void *CMoneyControllerParams_Ctor(void *arg0) {
    Func020278D4Obj *obj = arg0;

    ControllerParams_Ctor(obj);
    ControllerParams_SetType(obj, 0x4A);
    obj->unk_10 = 0;
    return obj;
}
