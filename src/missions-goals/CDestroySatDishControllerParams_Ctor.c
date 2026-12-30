/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02036BFCObj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02036BFCObj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Initializes the parameters of controller 63; the target +0x10 is null, the growth potion then stores the
 * satellite dish (object 0x28) in it. */
void *CDestroySatDishControllerParams_Ctor(void *params) {
    Func02036BFCObj *self = params;

    ControllerParams_Ctor();
    ControllerParams_SetType(self, 0x3F);
    self->unk_10 = 0;
    return self;
}
