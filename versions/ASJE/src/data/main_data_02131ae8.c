/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021319e4[];
extern u8 data_02131b64[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CArtButton_Dtor[];
extern u8 CArtButton_DeletingDtor[];
extern u8 IOptionPage_Update[];
extern u8 CArtButton_OnTouchStart[];
extern u8 IOptionPage_DeletingDtor[];
extern u8 IOptionPage_Dtor[];
extern u8 IOptionPage_Close[];
extern u8 IOptionPage_Open[];

u32 IOptionPage_vtable[7] = {(u32) &IOptionPage_Dtor,  (u32) &IOptionPage_DeletingDtor, (u32) &IOptionPage_Open,
                             (u32) &IOptionPage_Close, (u32) &IOptionPage_Update,       0x00000000,
                             (u32) &data_021319e4};
u32 CArtButton_vtable[11] = {(u32) &CArtButton_Dtor,
                             (u32) &CArtButton_DeletingDtor,
                             (u32) &IActorStylus_Update,
                             (u32) &CActorSprite_Draw,
                             (u32) &CActorSprite_DrawOam,
                             (u32) &CArtButton_OnTouchStart,
                             (u32) &IActorStylus_OnTouchMove,
                             (u32) &IActorStylus_OnTouchEnd,
                             (u32) &IActorStylus_OnClick,
                             0x00000000,
                             (u32) &data_02131b64};
