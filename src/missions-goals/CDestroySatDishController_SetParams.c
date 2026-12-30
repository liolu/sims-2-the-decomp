/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02036b60Src {
    u8 unk_00[0x10];
    s32 unk_10;
} Func02036b60Src;

typedef struct Func02036b60Obj {
    u8 unk_00[0x18];
    Func02036b60Src unk_18;
} Func02036b60Obj;

void ControllerParams_Copy(void *, void *);

/* Copies the common parameters and keeps at +0x28 the actor of the satellite dish to destroy (parameter +0x10). */
void CDestroySatDishController_SetParams(s32 controller, s32 params) {
    Func02036b60Obj *self   = (Func02036b60Obj *) controller;
    Func02036b60Src *source = (Func02036b60Src *) params;

    ControllerParams_Copy(&self->unk_18, source);
    self->unk_18.unk_10 = source->unk_10;
}
