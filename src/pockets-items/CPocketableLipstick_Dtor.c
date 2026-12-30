/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableLipstick_vtable;

/* Full destructor of the lipstick (CPocketableLipstick): restores the IPocketable vtable without freeing memory. */
void CPocketableLipstick_Dtor(M2C_UNK **self) {
    *self = &CPocketableLipstick_vtable;
    *self = &IPocketable_vtable;
}
