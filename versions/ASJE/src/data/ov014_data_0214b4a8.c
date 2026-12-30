/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CNavButton_Dtor[];
extern u8 CNavButton_DeletingDtor[];
extern u8 CNavButton_OnTouchEnd[];
extern u8 CNavButton_OnTouchMove[];
extern u8 CNavButton_OnTouchStart[];

u32 CNavButton_vtable[9] = {(u32) &CNavButton_Dtor,        (u32) &CNavButton_DeletingDtor, (u32) &IActorStylus_Update,
                            (u32) &CActorSprite_Draw,      (u32) &CActorSprite_DrawOam,    (u32) &CNavButton_OnTouchStart,
                            (u32) &CNavButton_OnTouchMove, (u32) &CNavButton_OnTouchEnd,   (u32) &IActorStylus_OnClick};
