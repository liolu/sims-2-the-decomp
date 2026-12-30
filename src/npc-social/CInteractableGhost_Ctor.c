/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableGhost_vtable;

/* Creates the interaction of the ghost (NPC 0x37), which offers no action. */
void CInteractableGhost_Ctor(CInteractableGhost *self, s32 owner) {
    self->vtable                         = &IInteractable_vtable;
    M2C_FIELD(((void *) self), s32 *, 4) = owner;
    self->actionCount                    = 0;
    self->insertIndex                    = 0;
    self->savedActionCount               = 0;
    self->unk_1C                         = 1;
    self->vtable                         = &CInteractableGhost_vtable;
    self->actionCount                    = 0;
}
