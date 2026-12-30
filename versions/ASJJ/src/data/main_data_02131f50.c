/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131f14[];
extern u8 data_02131f20[];
extern u8 data_02131ffc[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CTabGoals_Dtor[];
extern u8 GPMenu_CTabGoals_DeletingDtor[];
extern u8 GPMenu_CArrowButton_Dtor[];
extern u8 GPMenu_CArrowButton_DeletingDtor[];
extern u8 GPMenu_CArrowButton_OnTouchEnd[];
extern u8 GPMenu_CArrowButton_OnTouchMove[];
extern u8 GPMenu_CArrowButton_OnTouchStart[];
extern u8 GPMenu_CTabGoals_Update[];
extern u8 GPMenu_CTabGoals_Close[];
extern u8 GPMenu_CTabGoals_Open[];
extern u8 GPMenu_CTabGoals_OnHide[];
extern u8 GPMenu_CTabGoals_OnShow[];

u32 data_02131f50[8]               = {0x5047364E, 0x756E654D, 0x41433231, 0x776F7272,
                                      0x74747542, 0x00456E6F, 0x00000000, (u32) &data_02131f20};
u32 GPMenu_CTabGoals_vtable[9]     = {(u32) &GPMenu_CTabGoals_Dtor,
                                      (u32) &GPMenu_CTabGoals_DeletingDtor,
                                      (u32) &GPMenu_CTabGoals_OnShow,
                                      (u32) &GPMenu_CTabGoals_OnHide,
                                      (u32) &GPMenu_CTabGoals_Open,
                                      (u32) &GPMenu_CTabGoals_Update,
                                      (u32) &GPMenu_CTabGoals_Close,
                                      0x00000000,
                                      (u32) &data_02131f14};
u32 GPMenu_CArrowButton_vtable[11] = {(u32) &GPMenu_CArrowButton_Dtor,
                                      (u32) &GPMenu_CArrowButton_DeletingDtor,
                                      (u32) &IActorStylus_Update,
                                      (u32) &CActorSprite_Draw,
                                      (u32) &CActorSprite_DrawOam,
                                      (u32) &GPMenu_CArrowButton_OnTouchStart,
                                      (u32) &GPMenu_CArrowButton_OnTouchMove,
                                      (u32) &GPMenu_CArrowButton_OnTouchEnd,
                                      (u32) &IActorStylus_OnClick,
                                      0x00000000,
                                      (u32) &data_02131ffc};
