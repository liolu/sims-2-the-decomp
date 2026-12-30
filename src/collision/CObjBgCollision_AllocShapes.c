/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, s32);
s32 Mem_NewArray(s32, M2C_UNK, M2C_UNK);

/* Allocates the secondary shape array (+8) for capacity capacity (+6) and resets their count to zero. */
void CObjBgCollision_AllocShapes(CObjBgCollision *self, s8 capacity) {
    s32 byteSize;

    if (capacity == 0) {
        return;
    }
    byteSize                             = capacity * 4;
    self->shapeCapacity                  = capacity;
    M2C_FIELD(((void *) self), s32 *, 8) = Mem_NewArray(byteSize, 0, 4);
    Mem_Set((s32) self->shapes, 0, byteSize);
}
