/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CButtonPower_vtable;

/* Deleting destructor of the metal detector on/off button: IActorStylus base destructor, then frees the memory. */
M2C_UNK **CButtonPower_DeletingDtor(M2C_UNK **self) {
    *self = &CButtonPower_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
