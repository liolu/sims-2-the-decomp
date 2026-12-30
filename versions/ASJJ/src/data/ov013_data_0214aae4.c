/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov013_0214aaa0[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnClick[];
extern u8 CActorScratch_Dtor[];
extern u8 CActorScratch_DeletingDtor[];
extern u8 CScratchPlayMenu_Dtor[];
extern u8 CScratchPlayMenu_DeletingDtor[];
extern u8 CActorScratch_Update[];
extern u8 CActorScratch_OnTouchMove[];
extern u8 CActorScratch_OnTouchStart[];
extern u8 CScratchPlayMenu_Stop[];
extern u8 CScratchPlayMenu_Update[];
extern u8 CScratchPlayMenu_Start[];

u32 CScratchPlayMenu_vtable[7] = {(u32) &CScratchPlayMenu_Dtor,  (u32) &CScratchPlayMenu_DeletingDtor,
                                  (u32) &CScratchPlayMenu_Start, (u32) &CScratchPlayMenu_Update,
                                  (u32) &CScratchPlayMenu_Stop,  0x00000000,
                                  (u32) &data_ov013_0214aaa0};
u32 CActorScratch_vtable[9]    = {
    (u32) &CActorScratch_Dtor,        (u32) &CActorScratch_DeletingDtor, (u32) &CActorScratch_Update,
    (u32) &CActorSprite_Draw,         (u32) &CActorSprite_DrawOam,       (u32) &CActorScratch_OnTouchStart,
    (u32) &CActorScratch_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,    (u32) &IActorStylus_OnClick};
