#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
extern M2C_UNK gVolumeSliderImages;

/* At the start of a touch, gives the volume slider its pressed picture (gVolumeSliderImages) and palette 4. */
void CVolumeSlider_OnTouchStart(CVolumeSlider *self) {
    self->velocity.y = (self->velocity.y & ~0xF000) | 0x4000;
    CActorSprite_SetResource(self, &gVolumeSliderImages);
}
