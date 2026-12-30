#include "engine.h"
#include "m2c.h"

typedef struct Func0201CCE8Owner {
    u8 unk_00[0xE0];
    s32 unk_E0;
} Func0201CCE8Owner;

typedef struct Func0201CCE8Obj {
    u8 unk_00[0x38];
    Func0201CCE8Owner *unk_38;
} Func0201CCE8Obj;

void CControllerManager_KillChildren(void *, void *);

/* Kills the child controllers attached to the animated actor when the controller loses control. */
void CAnimationController_OnDeactivate(s32 arg0) {
    Func0201CCE8Obj *obj = (Func0201CCE8Obj *) arg0;

    CControllerManager_KillChildren(&obj->unk_38->unk_E0, obj);
}
