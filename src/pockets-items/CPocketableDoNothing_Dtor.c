/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableDoNothing_vtable;

/* Full destructor of a pocket item with no use (CPocketableDoNothing): restores the IPocketable vtable without
 * freeing memory. */
void CPocketableDoNothing_Dtor(M2C_UNK **self) {
    *self = &CPocketableDoNothing_vtable;
    *self = &IPocketable_vtable;
}
