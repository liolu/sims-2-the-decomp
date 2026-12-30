/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fe88[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CActorStylusPushbutton_Dtor[];
extern u8 CActorStylusPushbutton_DeletingDtor[];
extern u8 CActorStylusPushbutton_SetPressed[];
extern u8 CActorStylusPushbutton_OnTouchEnd[];
extern u8 CActorStylusPushbutton_OnTouchMove[];
extern u8 CActorStylusPushbutton_OnTouchStart[];

u32 data_0212fe94[9]                  = {0x41433232, 0x726F7463, 0x6C797453, 0x75507375,          0x75626873,
                                         0x6E6F7474, 0x00000000, 0x00000000, (u32) &data_0212fe88};
u32 CActorStylusPushbutton_vtable[10] = {(u32) &CActorStylusPushbutton_Dtor,
                                         (u32) &CActorStylusPushbutton_DeletingDtor,
                                         (u32) &IActorStylus_Update,
                                         (u32) &CActorSprite_Draw,
                                         (u32) &CActorSprite_DrawOam,
                                         (u32) &CActorStylusPushbutton_OnTouchStart,
                                         (u32) &CActorStylusPushbutton_OnTouchMove,
                                         (u32) &CActorStylusPushbutton_OnTouchEnd,
                                         (u32) &IActorStylus_OnClick,
                                         (u32) &CActorStylusPushbutton_SetPressed};
