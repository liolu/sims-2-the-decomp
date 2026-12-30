/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
M2C_UNK Sound_Play(s32);
extern M2C_UNK data_0211f850;

/* Touch on a volume slider: plays sound 0x159 and shows the pressed handle (palette 2). */
void GPMenu_CSoundSlider_OnTouchStart(GPMenu_CSoundSlider *self) {
    void *handle;

    Sound_Play(0x159);
    if (self->isPressed == 1) {
        return;
    }
    self->isPressed                = 1U;
    handle                         = self->handleSprite;
    M2C_FIELD(handle, s32 *, 0x14) = (s32) ((M2C_FIELD(handle, s32 *, 0x14) & ~0xF000) | 0x2000);
    CActorSprite_SetResource(self->handleSprite, &data_0211f850);
}
