/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CObjBgCollision_vtable;

void Mem_Delete(void *p);
void Mem_DeleteArray(void *p);

/* CObjBgCollision complete destructor: destroys the main shape if owned and all secondary shapes. */
u8 *CObjBgCollision_Dtor(CObjBgCollision *self) {
    s32 i;
    self->vtable = &CObjBgCollision_vtable;
    if ((void **) self->shapes != 0) {
        for (i = 0; i < self->shapeCount; i++) {
            if ((void *) self->mainShape == ((void **) self->shapes)[i]) {
                self->mainShape = 0;
            }
            Mem_Delete(((void **) self->shapes)[i]);
        }
        Mem_DeleteArray(self->shapes);
        self->shapes = 0;
    }
    self->shapeCount    = 0;
    self->shapeCapacity = 0;
    if ((void *) self->mainShape != 0) {
        if (self->ownsMainShape != 0) {
            Mem_Delete((void *) self->mainShape);
            self->ownsMainShape = 0;
        }
        self->mainShape = 0;
    }
    return ((u8 *) self);
}
