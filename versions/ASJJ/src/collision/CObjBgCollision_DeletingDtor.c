/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(void *);
extern M2C_UNK CObjBgCollision_vtable;

/* CObjBgCollision deleting destructor: destroys the actor's shapes, then frees the object's memory. */
void *CObjBgCollision_DeletingDtor(CObjBgCollision *self) {
    s32 shapeIndex;

    self->vtable = &CObjBgCollision_vtable;
    if ((s32) self->shapes != 0) {
        shapeIndex = 0;
        if ((s32) * (u8 *) &self->shapeCount > 0) {
            do {
                if (self->mainShape == ((s32 *) self->shapes)[shapeIndex]) {
                    self->mainShape = 0;
                }
                Mem_Delete((void *) ((s32 *) self->shapes)[shapeIndex]);
                shapeIndex += 1;
            } while (shapeIndex < (s32) * (u8 *) &self->shapeCount);
        }
        Mem_DeleteArray((s32) self->shapes);
        self->shapes = 0;
    }
    self->shapeCount    = 0U;
    self->shapeCapacity = 0;
    if (self->mainShape != 0) {
        if (self->ownsMainShape != 0) {
            Mem_Delete((void *) self->mainShape);
            self->ownsMainShape = 0U;
        }
        self->mainShape = 0;
    }
    Mem_Delete(self);
    return self;
}
