/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK CActorSprite_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);

/* Destroys the footprint of a piece of furniture on the blueprint and frees its memory. */
M2C_UNK **CGridObject_DeletingDtor(M2C_UNK **footprint) {
    *footprint = &CGridObject_vtable;
    CActorSprite_BaseDtor();
    Mem_Delete(footprint);
    return footprint;
}
