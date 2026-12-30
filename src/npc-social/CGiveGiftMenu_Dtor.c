#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CGiveGiftMenu_vtable;

/* Plain destructor of the gift menu CGiveGiftMenu: restores the CMenu vtable without freeing the memory. */
void CGiveGiftMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CGiveGiftMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
