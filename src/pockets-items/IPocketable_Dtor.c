#include "m2c.h"

extern M2C_UNK IPocketable_vtable;

/* Full destructor of the pocket item base; only restores the IPocketable vtable. */
void IPocketable_Dtor(M2C_UNK **self) {
    *self = &IPocketable_vtable;
}
