/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CGiveGiftMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Plain destructor of the gift menu CGiveGiftMenu: restores the CMenu vtable without freeing the memory. */
void CGiveGiftMenu_Dtor(M2C_UNK **self) {
    *self = &CGiveGiftMenu_vtable;
    *self = &CMenu_vtable;
}
