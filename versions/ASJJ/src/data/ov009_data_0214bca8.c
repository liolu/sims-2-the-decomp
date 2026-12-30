/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_OnTouchStart[];
extern u8 IActorStylus_Update[];
extern u8 CButtonRetrieve_Dtor[];
extern u8 CButtonRetrieve_DeletingDtor[];

u32 CButtonRetrieve_vtable[3] = {(u32) &CButtonRetrieve_Dtor, (u32) &CButtonRetrieve_DeletingDtor, (u32) &IActorStylus_Update};
u32 data_ov009_0214bcb4[6]    = {(u32) &CActorSprite_Draw,         (u32) &CActorSprite_DrawOam,
                                 (u32) &IActorStylus_OnTouchStart, (u32) &IActorStylus_OnTouchMove,
                                 (u32) &IActorStylus_OnTouchEnd,   (u32) &IActorStylus_OnClick};
