/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CActionButton_vtable;

/* CActionButton destructor with deletion: cleans the touch area then frees the memory. */
M2C_UNK **CActionButton_DeletingDtor(M2C_UNK **button) {
    *button = &CActionButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(button);
    return button;
}
