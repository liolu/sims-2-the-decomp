/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();

/* Deleting destructor of the lottery machine interaction: detaches the actor, notifies the GPMenu, then frees the
 * memory. */
M2C_UNK **CInteractableLottery_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableLottery_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
