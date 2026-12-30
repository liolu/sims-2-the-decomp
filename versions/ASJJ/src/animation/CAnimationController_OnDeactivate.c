#include "engine.h"
#include "m2c.h"

void CControllerManager_KillChildren(M2C_UNK, M2C_UNK);

/* Kills the child controllers attached to the animated actor when the controller loses control. */
void CAnimationController_OnDeactivate(s32 arg0) {
    CControllerManager_KillChildren(M2C_FIELD(arg0, s32 *, 0x38) + 0xE0, arg0);
}
