/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
M2C_UNK Sound_Play(s32);
extern M2C_UNK data_0211f8e8;

/* Start of the touch on an allowed action: shows the pressed button (palette 2) and plays sound 0x161. */
void GPMenu_CInteractSelector_OnTouchStart(GPMenu_CInteractSelector *self) {
    if (M2C_FIELD(self, u8 *, 0x94) != 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD((void *) self->scale.x, void **, 0xC), s32 *, 0x6C) == 2) {
        return;
    }
    if (M2C_FIELD(self, u8 *, 0x95) != 0) {
        return;
    }
    M2C_FIELD(self, u8 *, 0x95) = 1U;
    self->velocity.y            = (s32) ((self->velocity.y & ~0xF000) | 0x2000);
    CActorSprite_SetResource(self, &data_0211f8e8);
    if ((self->flags & 1) != 1) {
        return;
    }
    Sound_Play(0x161);
}
