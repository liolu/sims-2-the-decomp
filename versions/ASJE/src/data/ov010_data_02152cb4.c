/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov010_02152ca8[];
extern u8 data_ov010_02152d20[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CActorStylusPushbutton_OnTouchEnd[];
extern u8 CActorStylusPushbutton_OnTouchMove[];
extern u8 CActorStylusPushbutton_OnTouchStart[];
extern u8 CMooGooMonkey_Dtor[];
extern u8 CMooGooMonkey_DeletingDtor[];
extern u8 CMooGooMonkey_Stop[];
extern u8 CMooGooMonkey_Update[];
extern u8 CMooGooMonkey_Start[];
extern u8 CExitButton_Dtor[];
extern u8 CExitButton_DeletingDtor[];
extern u8 CExitButton_SetPressed[];

u32 data_ov010_02152cb4[6]  = {0x4D433331, 0x6F476F6F, 0x6E6F4D6F, 0x0079656B, 0x00000000, (u32) &data_ov010_02152ca8};
u32 CMooGooMonkey_vtable[7] = {(u32) &CMooGooMonkey_Dtor,   (u32) &CMooGooMonkey_DeletingDtor, (u32) &CMooGooMonkey_Start,
                               (u32) &CMooGooMonkey_Update, (u32) &CMooGooMonkey_Stop,         0x00000000,
                               (u32) &data_ov010_02152d20};
u32 CExitButton_vtable[10]  = {(u32) &CExitButton_Dtor,
                               (u32) &CExitButton_DeletingDtor,
                               (u32) &IActorStylus_Update,
                               (u32) &CActorSprite_Draw,
                               (u32) &CActorSprite_DrawOam,
                               (u32) &CActorStylusPushbutton_OnTouchStart,
                               (u32) &CActorStylusPushbutton_OnTouchMove,
                               (u32) &CActorStylusPushbutton_OnTouchEnd,
                               (u32) &IActorStylus_OnClick,
                               (u32) &CExitButton_SetPressed};
