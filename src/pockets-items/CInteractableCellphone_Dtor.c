/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableCellphone_vtable;
extern M2C_UNK data_02133b74;

/* Full destructor of the lost cellphone interaction (CInteractableCellphone): detaches the actor and warns the
 * GPMenu without freeing memory. */
void *CInteractableCellphone_Dtor(CInteractableCellphone *self) {
    self->vtable = &CInteractableCellphone_vtable;
    self->unk_20 = &data_02133b74;
    self->unk_20 = &IPocketable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
