/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021319dc[];
extern u8 data_02131bc8[];
extern u8 data_02131c24[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylusSlider_Update[];
extern u8 CVolumeSlider_DeletingDtor[];
extern u8 CVolumeSlider_Dtor[];
extern u8 CVolumeSlider_OnTouchStart[];
extern u8 CVolumeSlider_OnTouchMove[];
extern u8 CVolumeSlider_OnTouchEnd[];

u32 data_02131bdc[5]        = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131bc8, (u32) &data_021319dc, 0x00000000,
                               (u32) &data_02131c24};
u32 CVolumeSlider_vtable[9] = {
    (u32) &CVolumeSlider_Dtor,        (u32) &CVolumeSlider_DeletingDtor, (u32) &IActorStylusSlider_Update,
    (u32) &CActorSprite_Draw,         (u32) &CActorSprite_DrawOam,       (u32) &CVolumeSlider_OnTouchStart,
    (u32) &CVolumeSlider_OnTouchMove, (u32) &CVolumeSlider_OnTouchEnd,   (u32) &IActorStylus_OnClick};
