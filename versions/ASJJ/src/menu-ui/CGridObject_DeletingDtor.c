/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK CActorSprite_BaseDtor();
extern M2C_UNK CGridObject_vtable;

/* Destroys the footprint of a piece of furniture on the blueprint and frees its memory. */
M2C_UNK **CGridObject_DeletingDtor(M2C_UNK **footprint) {
    *footprint = &CGridObject_vtable;
    CActorSprite_BaseDtor();
    Mem_Delete(footprint);
    return footprint;
}
