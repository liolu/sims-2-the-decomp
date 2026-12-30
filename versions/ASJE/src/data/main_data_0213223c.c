/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213214c[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CToolButton_Dtor[];
extern u8 GPMenu_CToolButton_DeletingDtor[];
extern u8 GPMenu_CToolButton_OnTouchEnd[];
extern u8 GPMenu_CToolButton_OnTouchMove[];
extern u8 GPMenu_CToolButton_OnTouchStart[];

u32 GPMenu_CToolButton_vtable[11] = {(u32) &GPMenu_CToolButton_Dtor,
                                     (u32) &GPMenu_CToolButton_DeletingDtor,
                                     (u32) &IActorStylus_Update,
                                     (u32) &CActorSprite_Draw,
                                     (u32) &CActorSprite_DrawOam,
                                     (u32) &GPMenu_CToolButton_OnTouchStart,
                                     (u32) &GPMenu_CToolButton_OnTouchMove,
                                     (u32) &GPMenu_CToolButton_OnTouchEnd,
                                     (u32) &IActorStylus_OnClick,
                                     0x00000000,
                                     (u32) &data_0213214c};
