/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_BaseDtor(void *);
M2C_UNK IActorStylus_BaseDtor(void *);
M2C_UNK Mem_Delete(void *);
extern M2C_UNK CGridObject_vtable;
extern M2C_UNK CObjectButton_vtable;
extern s32 gScreen;

/* Destroys the furniture button, its footprint and the 3D actor it created if it still comes from the pocket, then
 * frees the memory. */
void *CObjectButton_DeletingDtor(CObjectButton *self) {
    void **roomActor;

    self->vtable = &CObjectButton_vtable;
    if ((self->isUsed != 0) && (self->isPlaceable != 0) && (self->isFromPocket != 0)) {
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        roomActor = (void **) self->roomActor;
        if (roomActor != NULL) {
            M2C_FIELD(*roomActor, M2C_UNK(**)(), 4)(roomActor);
        }
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
    }
    M2C_FIELD(((void *) self), M2C_UNK **, 0x90) = &CGridObject_vtable;
    CActorSprite_BaseDtor((u8 *) &self->scale.x);
    IActorStylus_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
