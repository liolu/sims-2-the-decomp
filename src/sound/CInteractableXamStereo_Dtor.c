/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableXamStereo_vtable;
extern M2C_UNK data_02134cac;

/* Complete destructor of the XAM stereo interaction (CInteractableXamStereo): detaches the actor and notifies the
 * GPMenu, without freeing the memory. */
void *CInteractableXamStereo_Dtor(CInteractableXamStereo *self) {
    self->vtable           = &CInteractableXamStereo_vtable;
    self->pocketableVtable = &data_02134cac;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
