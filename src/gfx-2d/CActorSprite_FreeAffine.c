/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Oam_FreeAffineSlot(s32);
M2C_UNK Oam_SetAffineIndex(void *, M2C_UNK);
s32 Oam_GetAffineIndex(void *);

/* Returns the affine slot of the sprite and switches it back to normal display, without scale or rotation. */
void CActorSprite_FreeAffine(CActorSprite *self) {
    s32 affineIndex;
    u32 affineMode;

    affineMode = (u32) (M2C_FIELD(self, volatile s32 *, 0x10) << 0x16) >> 0x1E;
    if ((affineMode != 1) && (affineMode != 3)) {
        return;
    }
    M2C_FIELD(self, volatile s32 *, 0x10) = (s32) (M2C_FIELD(self, volatile s32 *, 0x10) & ~0x300);
    M2C_FIELD(self, volatile s16 *, 0x42) = 0;
    affineIndex                           = Oam_GetAffineIndex((u8 *) &self->velocity.x);
    Oam_SetAffineIndex((u8 *) &self->velocity.x, 0);
    Oam_FreeAffineSlot(affineIndex);
}
