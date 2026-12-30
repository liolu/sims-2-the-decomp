/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableGrowthPotion_vtable;

/* Complete destructor of the growth potion (CPocketableGrowthPotion): restores the IPocketable virtual table
 * without freeing memory. */
void CPocketableGrowthPotion_Dtor(M2C_UNK **self) {
    *self = &CPocketableGrowthPotion_vtable;
    *self = &IPocketable_vtable;
}
