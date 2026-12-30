#include "m2c.h"
extern u8 CNPCButton_OnClick[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 CNPCButton_DeletingDtor[];
extern u8 CActorSprite_DrawOam[];
extern u8 IActorStylus_OnTouchStart[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_Update[];
extern u8 CNPCButton_Dtor[];
u32 CNPCButton_vtable[9] = {(u32) &CNPCButton_Dtor,          (u32) &CNPCButton_DeletingDtor, (u32) &IActorStylus_Update,
                            (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,    (u32) &IActorStylus_OnTouchStart,
                            (u32) &IActorStylus_OnTouchMove, (u32) &IActorStylus_OnTouchEnd, (u32) &CNPCButton_OnClick};
