/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 CMooGooActor_Dtor[];
extern u8 CMooGooActor_DeletingDtor[];
extern u8 CMooGooActor_Update[];

u32 CMooGooActor_vtable[5] = {(u32) &CMooGooActor_Dtor, (u32) &CMooGooActor_DeletingDtor, (u32) &CMooGooActor_Update,
                              (u32) &CActorSprite_Draw, (u32) &CActorSprite_DrawOam};
