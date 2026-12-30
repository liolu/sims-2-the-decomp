#include "m2c.h"
extern u8 CExitButton_DeletingDtor[];
extern u8 CExitButton_Dtor[];
extern u8 CActorSprite_Draw[];
extern u8 CExitButton_SetPressed[];
extern u8 IActorStylus_Update[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorStylusPushbutton_OnTouchMove[];
extern u8 CActorStylusPushbutton_OnTouchStart[];
extern u8 IActorStylus_OnClick[];
extern u8 CActorStylusPushbutton_OnTouchEnd[];
u32 CExitButton_vtable[10] = {(u32) &CExitButton_Dtor,
                              (u32) &CExitButton_DeletingDtor,
                              (u32) &IActorStylus_Update,
                              (u32) &CActorSprite_Draw,
                              (u32) &CActorSprite_DrawOam,
                              (u32) &CActorStylusPushbutton_OnTouchStart,
                              (u32) &CActorStylusPushbutton_OnTouchMove,
                              (u32) &CActorStylusPushbutton_OnTouchEnd,
                              (u32) &IActorStylus_OnClick,
                              (u32) &CExitButton_SetPressed};
