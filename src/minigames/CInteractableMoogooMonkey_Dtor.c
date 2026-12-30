/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableMoogooMonkey_vtable;

/* Complete destructor of the Moogoo Monkey cards interaction: detaches the actor and notifies the GPMenu without
 * freeing the memory. */
M2C_UNK **CInteractableMoogooMonkey_Dtor(M2C_UNK **self) {
    *self = &CInteractableMoogooMonkey_vtable;
    IInteractable_BaseDtor();
    return self;
}
