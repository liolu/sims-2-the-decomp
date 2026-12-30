/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CInteractSelector_OnClick[];
extern u8 GPMenu_CInteractSelector_OnTouchEnd[];
extern u8 GPMenu_CInteractSelector_DeletingDtor[];
extern u8 GPMenu_CInteractSelector_Dtor[];
extern u8 GPMenu_CInteractSelector_OnTouchStart[];
extern u8 GPMenu_CInteractSelector_OnTouchMove[];

u32 GPMenu_CInteractSelector_vtable[9] = {(u32) &GPMenu_CInteractSelector_Dtor,
                                          (u32) &GPMenu_CInteractSelector_DeletingDtor,
                                          (u32) &IActorStylus_Update,
                                          (u32) &CActorSprite_Draw,
                                          (u32) &CActorSprite_DrawOam,
                                          (u32) &GPMenu_CInteractSelector_OnTouchStart,
                                          (u32) &GPMenu_CInteractSelector_OnTouchMove,
                                          (u32) &GPMenu_CInteractSelector_OnTouchEnd,
                                          (u32) &GPMenu_CInteractSelector_OnClick};
