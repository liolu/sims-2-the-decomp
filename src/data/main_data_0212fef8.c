/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212feec[];
extern u8 data_0212ff58[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_OnTouchStart[];
extern u8 IActorStylus_Update[];
extern u8 IActorStylus_DeletingDtor[];
extern u8 IActorStylus_Dtor[];

u32 data_0212fef8[6]        = {0x41493231, 0x726F7463, 0x6C797453, 0x00007375, 0x00000000, (u32) &data_0212feec};
u32 IActorStylus_vtable[11] = {(u32) &IActorStylus_Dtor,
                               (u32) &IActorStylus_DeletingDtor,
                               (u32) &IActorStylus_Update,
                               (u32) &CActorSprite_Draw,
                               (u32) &CActorSprite_DrawOam,
                               (u32) &IActorStylus_OnTouchStart,
                               (u32) &IActorStylus_OnTouchMove,
                               (u32) &IActorStylus_OnTouchEnd,
                               (u32) &IActorStylus_OnClick,
                               0x00000000,
                               (u32) &data_0212ff58};
