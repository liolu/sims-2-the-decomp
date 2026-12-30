/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CActorSprite_BaseDtor();
extern M2C_UNK CGridObject_vtable;

/* Destructor of the furniture footprint on the blueprint; returns the object without freeing it. */
M2C_UNK **CGridObject_Dtor(M2C_UNK **footprint) {
    *footprint = &CGridObject_vtable;
    CActorSprite_BaseDtor();
    return footprint;
}
