/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134fb0[];
extern u8 data_02134fbc[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CPlacementMenu_Dtor[];
extern u8 CPlacementMenu_DeletingDtor[];
extern u8 CObjectButton_OnTouchEnd[];
extern u8 CObjectButton_OnTouchMove[];
extern u8 CObjectButton_OnTouchStart[];
extern u8 CObjectButton_DeletingDtor[];
extern u8 CObjectButton_Dtor[];
extern u8 CPlacementMenu_Stop[];
extern u8 CPlacementMenu_Update[];
extern u8 CPlacementMenu_Start[];

u32 CPlacementMenu_vtable[7] = {(u32) &CPlacementMenu_Dtor,   (u32) &CPlacementMenu_DeletingDtor, (u32) &CPlacementMenu_Start,
                                (u32) &CPlacementMenu_Update, (u32) &CPlacementMenu_Stop,         0x00000000,
                                (u32) &data_02134fb0};
u32 CObjectButton_vtable[11] = {(u32) &CObjectButton_Dtor,
                                (u32) &CObjectButton_DeletingDtor,
                                (u32) &IActorStylus_Update,
                                (u32) &CActorSprite_Draw,
                                (u32) &CActorSprite_DrawOam,
                                (u32) &CObjectButton_OnTouchStart,
                                (u32) &CObjectButton_OnTouchMove,
                                (u32) &CObjectButton_OnTouchEnd,
                                (u32) &IActorStylus_OnClick,
                                0x00000000,
                                (u32) &data_02134fbc};
