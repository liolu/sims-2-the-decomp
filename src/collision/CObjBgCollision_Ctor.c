#include "classes.h"
#include "m2c.h"

extern M2C_UNK CObjBgCollision_vtable;

/* Constructor of CObjBgCollision, the set of collision shapes of an actor (main shape at +0xC, array at +8),
 * initially empty. */
void CObjBgCollision_Ctor(CObjBgCollision *self) {
    self->vtable        = &CObjBgCollision_vtable;
    self->ownsMainShape = 0;
    self->shapeCount    = 0;
    self->shapeCapacity = 0;
    self->shapes        = 0;
    self->mainShape     = 0;
}
