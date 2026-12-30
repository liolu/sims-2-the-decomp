/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK CActorSprite_SetResource(void *, void *);
extern M2C_UNK gSoundSliderImages;

/* Changes the look of the slider handle: pressed = 1 pressed, 0 normal (palette pressed + 1, table
 * gSoundSliderImages). */
void GPMenu_CSoundSlider_SetPressed(GPMenu_CSoundSlider *self, u8 pressed) {
    s32 temp_lr;
    void *handle;
    if (pressed == self->isPressed) {
        return;
    }
    self->isPressed                = pressed;
    temp_lr                        = pressed + 1;
    handle                         = self->handleSprite;
    M2C_FIELD(handle, s32 *, 0x14) = (s32) ((M2C_FIELD(handle, s32 *, 0x14) & ~0xF000) | ((temp_lr & 0xF) << 0xC));
    CActorSprite_SetResource(self->handleSprite, (M2C_UNK *) ((s8 *) &gSoundSliderImages + (temp_lr * 8)));
}
