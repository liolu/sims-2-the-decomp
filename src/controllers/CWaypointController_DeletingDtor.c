/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType();
s32 CControllerManager_HasController();
M2C_UNK CController_BaseDtor();
M2C_UNK ControllerParams_Dtor();
M2C_UNK Mem_DeleteArray();
M2C_UNK Mem_Delete();
extern M2C_UNK CWaypointController_vtable;

/* Deleting destructor: frees the path (+0x60), removes the fade, makes the actor opaque (+0x210 = 0x1F) then frees
 * the controller. */
void *CWaypointController_DeletingDtor(CWaypointController *self) {
    self->vtable = &CWaypointController_vtable;
    if (self->path != 0) {
        Mem_DeleteArray();
        self->path = 0;
    }
    if ((self->keepFade == 0) && (CControllerManager_HasController(((u8 *) self->mover) + 0xE0, 0x46, 0) != 0)) {
        CControllerManager_KillByType(((u8 *) self->mover) + 0xE0, 0x46, 0);
    }
    self->mover->alpha = 0x1F;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
