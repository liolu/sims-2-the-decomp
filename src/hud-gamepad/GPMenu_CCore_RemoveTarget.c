#include "m2c.h"

typedef struct Func02067980Obj {
    u8 unk_00[0x34];
    s32 unk_34;
} Func02067980Obj;

M2C_UNK GPMenu_CTabInteract_RemoveTarget(s32);

/* Removes actor arg1 from the target list of the Interact tab (+0x34); to call when it disappears or is no longer
 * usable. */
void GPMenu_CCore_RemoveTarget(void *core) {
    Func02067980Obj *obj = core;

    GPMenu_CTabInteract_RemoveTarget(obj->unk_34);
}
