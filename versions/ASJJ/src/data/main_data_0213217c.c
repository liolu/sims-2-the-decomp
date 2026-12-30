/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 GPMenu_CSoundSlider_Dtor[];
extern u8 GPMenu_CSoundSlider_DeletingDtor[];
extern u8 GPMenu_CSoundSlider_OnTouchEnd[];
extern u8 GPMenu_CSoundSlider_OnTouchStart[];
extern u8 GPMenu_CSoundSlider_Update[];

u32 GPMenu_CSoundSlider_vtable[9] = {(u32) &GPMenu_CSoundSlider_Dtor,   (u32) &GPMenu_CSoundSlider_DeletingDtor,
                                     (u32) &GPMenu_CSoundSlider_Update, (u32) &CActorSprite_Draw,
                                     (u32) &CActorSprite_DrawOam,       (u32) &GPMenu_CSoundSlider_OnTouchStart,
                                     (u32) &IActorStylus_OnTouchMove,   (u32) &GPMenu_CSoundSlider_OnTouchEnd,
                                     (u32) &IActorStylus_OnClick};
