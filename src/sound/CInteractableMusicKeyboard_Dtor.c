/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableMusicKeyboard_vtable;

/* Complete destructor of the music mixer interaction (CInteractableMusicKeyboard): detaches the actor and notifies
 * the GPMenu, without freeing the memory. */
M2C_UNK **CInteractableMusicKeyboard_Dtor(M2C_UNK **self) {
    *self = &CInteractableMusicKeyboard_vtable;
    IInteractable_BaseDtor();
    return self;
}
