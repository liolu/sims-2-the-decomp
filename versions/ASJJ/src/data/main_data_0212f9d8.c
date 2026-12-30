/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 CActorSprite_Update[];
extern u8 CActorSprite_DeletingDtor[];
extern u8 CActorSprite_Dtor[];

u32 CActorSprite_vtable[5] = {(u32) &CActorSprite_Dtor, (u32) &CActorSprite_DeletingDtor, (u32) &CActorSprite_Update,
                              (u32) &CActorSprite_Draw, (u32) &CActorSprite_DrawOam};
