/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);

/* Destroys one of the two action buttons of the Pockets tab and frees its memory. */
M2C_UNK **GPMenu_CActionButton_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CActionButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
