/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CRotateButton_Dtor[];
extern u8 CRotateButton_DeletingDtor[];
extern u8 CRotateButton_OnTouchEnd[];
extern u8 CRotateButton_OnTouchMove[];
extern u8 CRotateButton_OnTouchStart[];

u32 CRotateButton_vtable[9] = {
    (u32) &CRotateButton_Dtor,        (u32) &CRotateButton_DeletingDtor, (u32) &IActorStylus_Update,
    (u32) &CActorSprite_Draw,         (u32) &CActorSprite_DrawOam,       (u32) &CRotateButton_OnTouchStart,
    (u32) &CRotateButton_OnTouchMove, (u32) &CRotateButton_OnTouchEnd,   (u32) &IActorStylus_OnClick};
