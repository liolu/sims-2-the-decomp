/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableLottery_vtable;

/* Complete destructor of the lottery machine interaction: detaches the actor and notifies the GPMenu without
 * freeing the memory. */
M2C_UNK **CInteractableLottery_Dtor(M2C_UNK **self) {
    *self = &CInteractableLottery_vtable;
    IInteractable_BaseDtor();
    return self;
}
