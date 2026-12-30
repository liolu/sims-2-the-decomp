/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02135120[];
extern u8 CActorSprite_Draw[];
extern u8 CActorSprite_Update[];
extern u8 CGridObject_DeletingDtor[];
extern u8 CGridObject_Dtor[];
extern u8 CGridObject_DrawOam[];

u32 CGridObject_vtable[7] = {(u32) &CGridObject_Dtor,  (u32) &CGridObject_DeletingDtor, (u32) &CActorSprite_Update,
                             (u32) &CActorSprite_Draw, (u32) &CGridObject_DrawOam,      0x00000000,
                             (u32) &data_02135120};
