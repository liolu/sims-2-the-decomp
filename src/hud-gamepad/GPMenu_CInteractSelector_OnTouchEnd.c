/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
extern M2C_UNK data_0211f8e0;

/* End of the touch on an action: restores the button's normal look (palette 1). */
void GPMenu_CInteractSelector_OnTouchEnd(GPMenu_CInteractSelector *self) {
    if (M2C_FIELD(self, u8 *, 0x94) != 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD((void *) self->scale.x, void **, 0xC), s32 *, 0x6C) == 2) {
        return;
    }
    if (M2C_FIELD(self, u8 *, 0x95) == 0) {
        return;
    }
    M2C_FIELD(self, u8 *, 0x95) = 0U;
    self->velocity.y            = (s32) ((self->velocity.y & ~0xF000) | 0x1000);
    CActorSprite_SetResource(self, &data_0211f8e0);
}
