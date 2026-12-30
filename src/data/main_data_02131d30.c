#include "m2c.h"
extern u8 IActorStylus_OnClick[];
extern u8 CVolumeSlider_OnTouchMove[];
extern u8 CVolumeSlider_OnTouchEnd[];
extern u8 CVolumeSlider_DeletingDtor[];
extern u8 CActorSprite_DrawOam[];
extern u8 CVolumeSlider_OnTouchStart[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylusSlider_Update[];
extern u8 CVolumeSlider_Dtor[];
u32 CVolumeSlider_vtable[9] = {
    (u32) &CVolumeSlider_Dtor,        (u32) &CVolumeSlider_DeletingDtor, (u32) &IActorStylusSlider_Update,
    (u32) &CActorSprite_Draw,         (u32) &CActorSprite_DrawOam,       (u32) &CVolumeSlider_OnTouchStart,
    (u32) &CVolumeSlider_OnTouchMove, (u32) &CVolumeSlider_OnTouchEnd,   (u32) &IActorStylus_OnClick};
