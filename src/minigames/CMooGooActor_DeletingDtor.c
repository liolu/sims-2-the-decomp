/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK CActorSprite_BaseDtor();
extern M2C_UNK CMooGooActor_vtable;

/* Deleting destructor of a Moogoo Monkey icon: CActorSprite base destructor, then frees the memory. */
M2C_UNK **CMooGooActor_DeletingDtor(M2C_UNK **self) {
    *self = &CMooGooActor_vtable;
    CActorSprite_BaseDtor();
    Mem_Delete(self);
    return self;
}
