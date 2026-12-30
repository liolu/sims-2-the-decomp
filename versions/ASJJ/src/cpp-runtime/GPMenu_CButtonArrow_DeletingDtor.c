/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CButtonArrow_vtable;

/* Destroys an arrow of the Relations tab and frees its memory. */
M2C_UNK **GPMenu_CButtonArrow_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CButtonArrow_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
