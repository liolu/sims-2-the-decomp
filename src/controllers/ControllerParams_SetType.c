#include "m2c.h"

typedef struct Func02018aa0Obj {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func02018aa0Obj;

/* Sets the controller type (+0xC) that these parameters will be used to create. */
void ControllerParams_SetType(Func02018aa0Obj *params, s32 ctrlType) {
    params->unk_0C = ctrlType;
}
