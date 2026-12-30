/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov009_0214bfc0[];
extern u8 data_ov009_0214c034[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 MD_Controller_Stop[];
extern u8 MD_Controller_Update[];
extern u8 MD_Controller_Start[];
extern u8 MD_Controller_DeletingDtor[];
extern u8 MD_Controller_Dtor[];
extern u8 CSliderDepth_Dtor[];
extern u8 CSliderDepth_Update[];
extern u8 CSliderDepth_OnTouchStart[];
extern u8 CSliderDepth_OnTouchEnd[];
extern u8 CSliderDepth_DeletingDtor[];

u32 data_ov009_0214bfcc[6]  = {0x444D3331, 0x6E6F435F, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_ov009_0214bfc0};
u32 MD_Controller_vtable[7] = {(u32) &MD_Controller_Dtor,   (u32) &MD_Controller_DeletingDtor, (u32) &MD_Controller_Start,
                               (u32) &MD_Controller_Update, (u32) &MD_Controller_Stop,         0x00000000,
                               (u32) &data_ov009_0214c034};
u32 CSliderDepth_vtable[9]  = {
    (u32) &CSliderDepth_Dtor,        (u32) &CSliderDepth_DeletingDtor, (u32) &CSliderDepth_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,      (u32) &CSliderDepth_OnTouchStart,
    (u32) &IActorStylus_OnTouchMove, (u32) &CSliderDepth_OnTouchEnd,   (u32) &IActorStylus_OnClick};
