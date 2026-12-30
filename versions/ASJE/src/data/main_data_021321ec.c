/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132164[];
extern u8 data_02132170[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CTabPockets_Dtor[];
extern u8 GPMenu_CTabPockets_DeletingDtor[];
extern u8 GPMenu_CPocketButton_Dtor[];
extern u8 GPMenu_CPocketButton_DeletingDtor[];
extern u8 GPMenu_CPocketButton_OnTouchEnd[];
extern u8 GPMenu_CPocketButton_OnTouchMove[];
extern u8 GPMenu_CPocketButton_OnTouchStart[];
extern u8 GPMenu_CTabPockets_Update[];
extern u8 GPMenu_CTabPockets_Close[];
extern u8 GPMenu_CTabPockets_Open[];
extern u8 GPMenu_CTabPockets_OnHide[];
extern u8 GPMenu_CTabPockets_OnShow[];

u32 GPMenu_CTabPockets_vtable[9]    = {(u32) &GPMenu_CTabPockets_Dtor,
                                       (u32) &GPMenu_CTabPockets_DeletingDtor,
                                       (u32) &GPMenu_CTabPockets_OnShow,
                                       (u32) &GPMenu_CTabPockets_OnHide,
                                       (u32) &GPMenu_CTabPockets_Open,
                                       (u32) &GPMenu_CTabPockets_Update,
                                       (u32) &GPMenu_CTabPockets_Close,
                                       0x00000000,
                                       (u32) &data_02132170};
u32 GPMenu_CPocketButton_vtable[11] = {(u32) &GPMenu_CPocketButton_Dtor,
                                       (u32) &GPMenu_CPocketButton_DeletingDtor,
                                       (u32) &IActorStylus_Update,
                                       (u32) &CActorSprite_Draw,
                                       (u32) &CActorSprite_DrawOam,
                                       (u32) &GPMenu_CPocketButton_OnTouchStart,
                                       (u32) &GPMenu_CPocketButton_OnTouchMove,
                                       (u32) &GPMenu_CPocketButton_OnTouchEnd,
                                       (u32) &IActorStylus_OnClick,
                                       0x00000000,
                                       (u32) &data_02132164};
