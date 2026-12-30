/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f7e8[];
extern u8 data_02133224[];
extern u8 data_02133294[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_Update[];
extern u8 CSpamMenu_Dtor[];
extern u8 CSpamMenu_DeletingDtor[];
extern u8 CSpamMenu_Stop[];
extern u8 CSpamMenu_Update[];
extern u8 CSpamMenu_Start[];
extern u8 CActionButton_Dtor[];
extern u8 CActionButton_DeletingDtor[];
extern u8 CActionButton_OnTouchStart[];
extern u8 CActionButton_OnTouchEnd[];
extern u8 CActionButton_OnClick[];

u32 data_02133230[5]        = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02133224, (u32) &data_0212f7e8, 0x00000000,
                               (u32) &data_02133230};
u32 CSpamMenu_vtable[7]     = {(u32) &CSpamMenu_Dtor,   (u32) &CSpamMenu_DeletingDtor, (u32) &CSpamMenu_Start,
                               (u32) &CSpamMenu_Update, (u32) &CSpamMenu_Stop,         0x00000000,
                               (u32) &data_02133294};
u32 CActionButton_vtable[9] = {
    (u32) &CActionButton_Dtor,       (u32) &CActionButton_DeletingDtor, (u32) &IActorStylus_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,       (u32) &CActionButton_OnTouchStart,
    (u32) &IActorStylus_OnTouchMove, (u32) &CActionButton_OnTouchEnd,   (u32) &CActionButton_OnClick};
