#include "classes.h"
#include "m2c.h"

/* Returns the actor's main collision shape, stored at +0xC. */
s32 CObjBgCollision_GetMainShape(CObjBgCollision *self) {
    return self->mainShape;
}
