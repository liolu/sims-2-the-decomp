/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_Delete(void *);
M2C_UNK Bubble_Hide(void *);
extern M2C_UNK CNPCConverseController_vtable;

/* Deleting destructor: removes the speech bubble still shown (+0x214), then frees the controller. */
void *CNPCConverseController_DeletingDtor(CNPCConverseController *self) {
    CActor *actor;

    self->vtable = &CNPCConverseController_vtable;
    actor        = self->actor;
    if (((u32) (actor->unk_218 << 0x1F) >> 0x1F) == 1) {
        Bubble_Hide((u8 *) actor + 0x214);
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
