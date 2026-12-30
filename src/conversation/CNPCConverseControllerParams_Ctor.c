/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02027DB4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02027DB4Obj;

void ControllerParams_SetType(void *, s32);
void ControllerParams_Ctor(void *);

/* Constructor of the CNPCConverseController parameters: null partner (+0x10). */
void *CNPCConverseControllerParams_Ctor(void *arg0) {
    Func02027DB4Obj *obj = arg0;

    ControllerParams_Ctor(obj);
    ControllerParams_SetType(obj, 0x17);
    obj->unk_10 = 0;
    return obj;
}
