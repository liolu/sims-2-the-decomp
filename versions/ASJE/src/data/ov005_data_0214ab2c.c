/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fdac[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 data_ov005_0214ab1c[];
extern u8 data_ov005_0214ab78[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_Update[];
extern u8 CPushButton_Dtor[];
extern u8 CPushButton_DeletingDtor[];
extern u8 CPushButton_OnTouchStart[];
extern u8 CPushButton_OnClick[];
extern u8 CPushButton_OnTouchMove[];
extern u8 CPushButton_SetPressed[];

u32 data_ov005_0214ab2c[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov005_0214ab1c, (u32) &data_0212fdac, 0x00000000,
                              (u32) &data_ov005_0214ab78};
u32 CPushButton_vtable[10] = {(u32) &CPushButton_Dtor,        (u32) &CPushButton_DeletingDtor, (u32) &IActorStylus_Update,
                              (u32) &CActorSprite_Draw,       (u32) &CActorSprite_DrawOam,     (u32) &CPushButton_OnTouchStart,
                              (u32) &CPushButton_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,  (u32) &CPushButton_OnClick,
                              (u32) &CPushButton_SetPressed};
