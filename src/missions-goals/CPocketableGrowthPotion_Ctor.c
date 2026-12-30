/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

void *ObjectDef_GetObject();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableGrowthPotion_vtable;

/* Creates the growth potion (object 0x51) as a usable pocket item. */
void *CPocketableGrowthPotion_Ctor(CPocketableGrowthPotion *self) {
    self->vtable               = &IPocketable_vtable;
    self->itemId               = 0x51;
    self->price                = (s32) M2C_FIELD(ObjectDef_GetObject(), s16 *, 0xE);
    M2C_FIELD(self, s8 *, 0xC) = 1;
    M2C_FIELD(self, s8 *, 0xD) = 0;
    self->vtable               = &CPocketableGrowthPotion_vtable;
    return self;
}
