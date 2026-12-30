#include "m2c.h"
extern u8 CActorSprite_Draw[];
extern u8 CActorSprite_DrawOam[];
extern u8 IActorStylus_OnTouchStart[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnClick[];
u32 data_ov009_0214c194[6] = {(u32) &CActorSprite_Draw,         (u32) &CActorSprite_DrawOam,
                              (u32) &IActorStylus_OnTouchStart, (u32) &IActorStylus_OnTouchMove,
                              (u32) &IActorStylus_OnTouchEnd,   (u32) &IActorStylus_OnClick};
