/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CListButton_Dtor[];
extern u8 GPMenu_CListButton_DeletingDtor[];
extern u8 GPMenu_CListButton_OnTouchStart[];
extern u8 GPMenu_CListButton_OnTouchMove[];

u32 GPMenu_CListButton_vtable[9] = {(u32) &GPMenu_CListButton_Dtor,
                                    (u32) &GPMenu_CListButton_DeletingDtor,
                                    (u32) &IActorStylus_Update,
                                    (u32) &CActorSprite_Draw,
                                    (u32) &CActorSprite_DrawOam,
                                    (u32) &GPMenu_CListButton_OnTouchStart,
                                    (u32) &GPMenu_CListButton_OnTouchMove,
                                    (u32) &IActorStylus_OnTouchEnd,
                                    (u32) &IActorStylus_OnClick};
