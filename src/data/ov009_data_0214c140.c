#include "m2c.h"
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 CSliderDepth_OnTouchEnd[];
extern u8 CSliderDepth_DeletingDtor[];
extern u8 CActorSprite_DrawOam[];
extern u8 CSliderDepth_OnTouchStart[];
extern u8 CActorSprite_Draw[];
extern u8 CSliderDepth_Update[];
extern u8 CSliderDepth_Dtor[];
u32 CSliderDepth_vtable[9] = {
    (u32) &CSliderDepth_Dtor,        (u32) &CSliderDepth_DeletingDtor, (u32) &CSliderDepth_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,      (u32) &CSliderDepth_OnTouchStart,
    (u32) &IActorStylus_OnTouchMove, (u32) &CSliderDepth_OnTouchEnd,   (u32) &IActorStylus_OnClick};
