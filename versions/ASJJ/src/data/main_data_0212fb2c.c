/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fb20[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_OnTouchStart[];
extern u8 IActorStylusSlider_Update[];
extern u8 IActorStylusSlider_DeletingDtor[];
extern u8 IActorStylusSlider_Dtor[];

u32 data_0212fb2c[8]             = {0x41493831, 0x726F7463, 0x6C797453, 0x6C537375,
                                    0x72656469, 0x00000000, 0x00000000, (u32) &data_0212fb20};
u32 IActorStylusSlider_vtable[9] = {(u32) &IActorStylusSlider_Dtor,   (u32) &IActorStylusSlider_DeletingDtor,
                                    (u32) &IActorStylusSlider_Update, (u32) &CActorSprite_Draw,
                                    (u32) &CActorSprite_DrawOam,      (u32) &IActorStylus_OnTouchStart,
                                    (u32) &IActorStylus_OnTouchMove,  (u32) &IActorStylus_OnTouchEnd,
                                    (u32) &IActorStylus_OnClick};
