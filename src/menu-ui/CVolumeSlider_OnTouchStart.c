#include "globals.h"
#include "m2c.h"

typedef struct Func020570e4Obj {
    u8 unk_00[0x14];
    s32 unk_14;
} Func020570e4Obj;

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);

/* At the start of a touch, gives the volume slider its pressed picture (gVolumeSliderImages) and palette 4. */
void CVolumeSlider_OnTouchStart(void *self) {
    Func020570e4Obj *slider = self;

    slider->unk_14 = (slider->unk_14 & ~0xF000) | 0x4000;
    CActorSprite_SetResource(slider, &gVolumeSliderImages);
}
