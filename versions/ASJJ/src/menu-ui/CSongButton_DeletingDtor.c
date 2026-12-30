/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CSongButton_vtable;

/* Deleting destructor of the song button CSongButton: cleans up its IActorStylus base, then frees the memory. */
M2C_UNK **CSongButton_DeletingDtor(M2C_UNK **self) {
    *self = &CSongButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
