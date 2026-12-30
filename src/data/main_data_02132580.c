/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132518[];
extern u8 data_0213260c[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CTabRelations_Dtor[];
extern u8 GPMenu_CTabRelations_DeletingDtor[];
extern u8 GPMenu_CButtonArrow_Dtor[];
extern u8 GPMenu_CButtonArrow_DeletingDtor[];
extern u8 GPMenu_CButtonArrow_OnTouchEnd[];
extern u8 GPMenu_CButtonArrow_OnTouchMove[];
extern u8 GPMenu_CButtonArrow_OnTouchStart[];
extern u8 GPMenu_CTabRelations_Update[];
extern u8 GPMenu_CTabRelations_Close[];
extern u8 GPMenu_CTabRelations_Open[];
extern u8 GPMenu_CTabRelations_OnHide[];
extern u8 GPMenu_CTabRelations_OnShow[];

u32 GPMenu_CTabRelations_vtable[9] = {(u32) &GPMenu_CTabRelations_Dtor,
                                      (u32) &GPMenu_CTabRelations_DeletingDtor,
                                      (u32) &GPMenu_CTabRelations_OnShow,
                                      (u32) &GPMenu_CTabRelations_OnHide,
                                      (u32) &GPMenu_CTabRelations_Open,
                                      (u32) &GPMenu_CTabRelations_Update,
                                      (u32) &GPMenu_CTabRelations_Close,
                                      0x00000000,
                                      (u32) &data_02132518};
u32 GPMenu_CButtonArrow_vtable[11] = {(u32) &GPMenu_CButtonArrow_Dtor,
                                      (u32) &GPMenu_CButtonArrow_DeletingDtor,
                                      (u32) &IActorStylus_Update,
                                      (u32) &CActorSprite_Draw,
                                      (u32) &CActorSprite_DrawOam,
                                      (u32) &GPMenu_CButtonArrow_OnTouchStart,
                                      (u32) &GPMenu_CButtonArrow_OnTouchMove,
                                      (u32) &GPMenu_CButtonArrow_OnTouchEnd,
                                      (u32) &IActorStylus_OnClick,
                                      0x00000000,
                                      (u32) &data_0213260c};
