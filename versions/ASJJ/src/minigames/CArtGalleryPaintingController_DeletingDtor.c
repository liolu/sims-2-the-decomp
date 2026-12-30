/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(void *);
extern M2C_UNK CArtGalleryPaintingController_vtable;

/* Deleting destructor: frees the grid (+0x30), the texture buffer (+0x34), then the controller itself. */
void *CArtGalleryPaintingController_DeletingDtor(CArtGalleryPaintingController *self) {
    self->vtable = &CArtGalleryPaintingController_vtable;
    Mem_Delete(self->canvas);
    Mem_DeleteArray(self->textureBuffer);
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
