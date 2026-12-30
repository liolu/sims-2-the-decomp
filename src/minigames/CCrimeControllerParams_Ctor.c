/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020364C0Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func020364C0Obj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Prepares the parameters of controller 50 (anti-goon minigame); the linked menu block (+0x10) is set to 0. */
void *CCrimeControllerParams_Ctor(void *block) {
    Func020364C0Obj *obj = block;

    ControllerParams_Ctor();
    ControllerParams_SetType(obj, 0x32);
    obj->unk_10 = 0;
    return obj;
}
