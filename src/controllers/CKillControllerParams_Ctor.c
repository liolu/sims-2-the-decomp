/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02019684Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    s8 unk_14;
} Func02019684Obj;

void ControllerParams_Ctor(void *);
void ControllerParams_SetType(void *, s32);

/* Constructor of the CKillController parameters: null target actor (+0x10, meaning itself) and no removal from the
 * room table (+0x14). */
void *CKillControllerParams_Ctor(void *arg0) {
    Func02019684Obj *obj = arg0;

    ControllerParams_Ctor(obj);
    ControllerParams_SetType(obj, 0x1E);
    obj->unk_10 = 0;
    obj->unk_14 = 0;
    return obj;
}
