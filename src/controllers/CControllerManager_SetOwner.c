#include "m2c.h"

typedef struct Func01FFAB70Obj {
    u8 unk_00[0x4C];
    s32 unk_4C;
} Func01FFAB70Obj;

/* Stores at +0x4C the actor that owns the controller manager. */
void CControllerManager_SetOwner(void *self, s32 owner) {
    Func01FFAB70Obj *obj = self;
    obj->unk_4C          = owner;
}
