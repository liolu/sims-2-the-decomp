/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActor_BaseDtor(void *);
M2C_UNK CActorSprite_FreeAffine(void *);
M2C_UNK CActorSprite_FreeTiles();
M2C_UNK Mem_Delete(void *);
M2C_UNK CActorSprite_ReleasePalette(void *);
extern M2C_UNK CActorSprite_vtable;

/* Deleting destructor of CActorSprite: frees tiles and affine slot, then the sprite memory. */
void *CActorSprite_DeletingDtor(CActorSprite *self) {
    u32 affineMode;

    self->vtable = &CActorSprite_vtable;
    CActorSprite_FreeTiles();
    CActorSprite_ReleasePalette(self);
    affineMode = (u32) (self->velocity.x << 0x16) >> 0x1E;
    if ((affineMode == 1) || (affineMode == 3)) {
        CActorSprite_FreeAffine(self);
    }
    CActor_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
