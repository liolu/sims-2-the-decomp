/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134bf4[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CBlueprintStylus_Dtor[];
extern u8 CBlueprintStylus_DeletingDtor[];
extern u8 CBlueprintStylus_OnTouchEnd[];
extern u8 CBlueprintStylus_OnTouchMove[];
extern u8 CBlueprintStylus_OnTouchStart[];

u32 CBlueprintStylus_vtable[11] = {(u32) &CBlueprintStylus_Dtor,
                                   (u32) &CBlueprintStylus_DeletingDtor,
                                   (u32) &IActorStylus_Update,
                                   (u32) &CActorSprite_Draw,
                                   (u32) &CActorSprite_DrawOam,
                                   (u32) &CBlueprintStylus_OnTouchStart,
                                   (u32) &CBlueprintStylus_OnTouchMove,
                                   (u32) &CBlueprintStylus_OnTouchEnd,
                                   (u32) &IActorStylus_OnClick,
                                   0x00000000,
                                   (u32) &data_02134bf4};
