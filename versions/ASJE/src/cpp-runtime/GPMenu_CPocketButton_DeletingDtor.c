/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CPocketButton_vtable;

/* Destroys the button of a pocket item and frees its memory. */
M2C_UNK **GPMenu_CPocketButton_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CPocketButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
