/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Destructor of the room blueprint touch area; returns the object without freeing it. */
M2C_UNK **CBlueprintStylus_Dtor(M2C_UNK **area) {
    *area = &CBlueprintStylus_vtable;
    IActorStylus_BaseDtor();
    return area;
}
