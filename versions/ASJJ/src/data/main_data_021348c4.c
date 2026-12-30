/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f9ec[];
extern u8 data_021348b4[];
extern u8 data_02134910[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CPaletteButton_Dtor[];
extern u8 CPaletteButton_DeletingDtor[];
extern u8 CPaletteButton_OnTouchStart[];

u32 data_021348c4[5]         = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021348b4, (u32) &data_0212f9ec, 0x00000000,
                                (u32) &data_02134910};
u32 CPaletteButton_vtable[9] = {
    (u32) &CPaletteButton_Dtor,      (u32) &CPaletteButton_DeletingDtor, (u32) &IActorStylus_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,        (u32) &CPaletteButton_OnTouchStart,
    (u32) &IActorStylus_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,     (u32) &IActorStylus_OnClick};
