/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets the controller that opens one or two menus (type 0x37): copies two 5-word menu requests (id, screen, three
 * arguments) at +0x10 and +0x24. */
void CMenuSwitchController_SetParams(s32 controller, s32 params) {
    ControllerParams_Copy(controller + 0x18, params);
    M2C_FIELD(controller, s32 *, 0x28) = (s32) M2C_FIELD(params, s32 *, 0x10);
    M2C_FIELD(controller, s32 *, 0x2C) = (s32) M2C_FIELD(params, s32 *, 0x14);
    M2C_FIELD(controller, s32 *, 0x30) = (s32) M2C_FIELD(params, s32 *, 0x18);
    M2C_FIELD(controller, s32 *, 0x34) = (s32) M2C_FIELD(params, s32 *, 0x1C);
    M2C_FIELD(controller, s32 *, 0x38) = (s32) M2C_FIELD(params, s32 *, 0x20);
    M2C_FIELD(controller, s32 *, 0x3C) = (s32) M2C_FIELD(params, s32 *, 0x24);
    M2C_FIELD(controller, s32 *, 0x40) = (s32) M2C_FIELD(params, s32 *, 0x28);
    M2C_FIELD(controller, s32 *, 0x44) = (s32) M2C_FIELD(params, s32 *, 0x2C);
    M2C_FIELD(controller, s32 *, 0x48) = (s32) M2C_FIELD(params, s32 *, 0x30);
    M2C_FIELD(controller, s32 *, 0x4C) = (s32) M2C_FIELD(params, s32 *, 0x34);
}
