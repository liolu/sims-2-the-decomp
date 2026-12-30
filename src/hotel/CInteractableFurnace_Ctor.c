/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK CInteractableFurnace_UpdateActions();
extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableFurnace_vtable;

/* Creates the nuclear furnace (object 0x1F) and computes its actions from the fuel rods and the detector. */
void *CInteractableFurnace_Ctor(CInteractableFurnace *self, s32 owner) {
    self->vtable                         = &IInteractable_vtable;
    M2C_FIELD(((void *) self), s32 *, 4) = owner;
    self->actionCount                    = 0;
    self->insertIndex                    = 0;
    self->savedActionCount               = 0;
    self->unk_1C                         = 1;
    self->vtable                         = &CInteractableFurnace_vtable;
    CInteractableFurnace_UpdateActions(self);
    return self;
}
