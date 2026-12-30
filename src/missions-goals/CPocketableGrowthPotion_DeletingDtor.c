/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableGrowthPotion_vtable;

/* Destructor of the growth potion (CPocketableGrowthPotion), freeing its memory. */
M2C_UNK **CPocketableGrowthPotion_DeletingDtor(M2C_UNK **self) {
    *self = &CPocketableGrowthPotion_vtable;
    *self = &IPocketable_vtable;
    Mem_Delete(self);
    return self;
}
