/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableFood_vtable;

/* Full destructor of a pocket food item (CPocketableFood): restores the IPocketable vtable without freeing memory. */
void CPocketableFood_Dtor(M2C_UNK **self) {
    *self = &CPocketableFood_vtable;
    *self = &IPocketable_vtable;
}
