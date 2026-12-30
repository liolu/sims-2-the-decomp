/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CNPCButton_vtable;

/* CNPCButton destructor with deletion: cleans the touch area then frees the memory. */
M2C_UNK **CNPCButton_DeletingDtor(M2C_UNK **button) {
    *button = &CNPCButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(button);
    return button;
}
