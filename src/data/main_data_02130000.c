/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CActorStylusPushbutton_SetPressed[];
extern u8 CActorStylusPushbutton_OnTouchEnd[];
extern u8 CActorStylusPushbutton_OnTouchMove[];
extern u8 CActorStylusPushbutton_OnTouchStart[];

u32 data_02130000[8] = {(u32) &IActorStylus_Update,
                        (u32) &CActorSprite_Draw,
                        (u32) &CActorSprite_DrawOam,
                        (u32) &CActorStylusPushbutton_OnTouchStart,
                        (u32) &CActorStylusPushbutton_OnTouchMove,
                        (u32) &CActorStylusPushbutton_OnTouchEnd,
                        (u32) &IActorStylus_OnClick,
                        (u32) &CActorStylusPushbutton_SetPressed};
