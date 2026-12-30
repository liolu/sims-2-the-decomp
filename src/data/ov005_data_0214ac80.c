#include "m2c.h"
extern u8 CPushButton_DeletingDtor[];
extern u8 CPushButton_Dtor[];
extern u8 CActorSprite_Draw[];
extern u8 CPushButton_SetPressed[];
extern u8 IActorStylus_Update[];
extern u8 CActorSprite_DrawOam[];
extern u8 CPushButton_OnTouchMove[];
extern u8 CPushButton_OnTouchStart[];
extern u8 CPushButton_OnClick[];
extern u8 IActorStylus_OnTouchEnd[];
u32 CPushButton_vtable[10] = {(u32) &CPushButton_Dtor,        (u32) &CPushButton_DeletingDtor, (u32) &IActorStylus_Update,
                              (u32) &CActorSprite_Draw,       (u32) &CActorSprite_DrawOam,     (u32) &CPushButton_OnTouchStart,
                              (u32) &CPushButton_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,  (u32) &CPushButton_OnClick,
                              (u32) &CPushButton_SetPressed};
