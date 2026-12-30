/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CListButton_vtable;

/* Destroys the touch area of the goal list and frees its memory. */
M2C_UNK **GPMenu_CListButton_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CListButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
