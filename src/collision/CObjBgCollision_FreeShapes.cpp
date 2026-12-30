/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern "C" void Mem_Delete(void *);
extern "C" void Mem_DeleteArray(void *);

/* Destroys all secondary shapes of the actor and frees their array (+8). */
extern "C" void CObjBgCollision_FreeShapes(CObjBgCollision *self) {
    s32 i;
    s32 n;
    if (self->shapes != NULL) {
        i = 0;
        n = self->shapeCount;
        if (n > 0) {
            do {
                if (self->mainShape == (s32) ((void **) self->shapes)[i]) {
                    self->mainShape = 0;
                }
                Mem_Delete(((void **) self->shapes)[i]);
                i++;
            } while (i < self->shapeCount);
        }
        Mem_DeleteArray(self->shapes);
        self->shapes = NULL;
    }
    self->shapeCount    = 0;
    self->shapeCapacity = 0;
}
