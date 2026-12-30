/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f9ec[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 data_ov005_0214a77c[];
extern u8 data_ov005_0214a7d8[];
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

u32 data_ov005_0214a78c[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov005_0214a77c, (u32) &data_0212f9ec, 0x00000000,
                              (u32) &data_ov005_0214a7d8};
u32 CPushButton_vtable[10] = {(u32) &CPushButton_Dtor,        (u32) &CPushButton_DeletingDtor, (u32) &IActorStylus_Update,
                              (u32) &CActorSprite_Draw,       (u32) &CActorSprite_DrawOam,     (u32) &CPushButton_OnTouchStart,
                              (u32) &CPushButton_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,  (u32) &CPushButton_OnClick,
                              (u32) &CPushButton_SetPressed};
