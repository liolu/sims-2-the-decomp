#include "m2c.h"
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 GPMenu_CCountableButton_DeletingDtor[];
extern u8 CActorSprite_DrawOam[];
extern u8 GPMenu_CCountableButton_OnTouchStart[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CCountableButton_Dtor[];
u32 GPMenu_CCountableButton_vtable[9] = {(u32) &GPMenu_CCountableButton_Dtor, (u32) &GPMenu_CCountableButton_DeletingDtor,
                                         (u32) &IActorStylus_Update,          (u32) &CActorSprite_Draw,
                                         (u32) &CActorSprite_DrawOam,         (u32) &GPMenu_CCountableButton_OnTouchStart,
                                         (u32) &IActorStylus_OnTouchMove,     (u32) &IActorStylus_OnTouchEnd,
                                         (u32) &IActorStylus_OnClick};
