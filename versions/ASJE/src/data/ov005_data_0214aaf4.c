/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_Update[];
extern u8 CSongButton_SetPressed[];
extern u8 CSongButton_Dtor[];
extern u8 CSongButton_DeletingDtor[];
extern u8 CSongButton_OnTouchStart[];
extern u8 CSongButton_OnClick[];
extern u8 CSongButton_OnTouchMove[];

u32 CSongButton_vtable[10] = {(u32) &CSongButton_Dtor,        (u32) &CSongButton_DeletingDtor, (u32) &IActorStylus_Update,
                              (u32) &CActorSprite_Draw,       (u32) &CActorSprite_DrawOam,     (u32) &CSongButton_OnTouchStart,
                              (u32) &CSongButton_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,  (u32) &CSongButton_OnClick,
                              (u32) &CSongButton_SetPressed};
