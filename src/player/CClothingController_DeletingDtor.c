/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_Delete(void *);
extern M2C_UNK CClothingController_vtable;

/* Sets bit 0x40 of the actor's animation state (+0x1F8) again, destroys the controller and frees its memory. */
void *CClothingController_DeletingDtor(CClothingController *self) {
    CActor *actor;

    self->vtable   = &CClothingController_vtable;
    actor          = self->actor;
    actor->unk_1F8 = (u16) (actor->unk_1F8 | 0x40);
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
