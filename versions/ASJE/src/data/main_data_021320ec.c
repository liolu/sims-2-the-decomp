/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fdac[];
extern u8 data_021320cc[];
extern u8 data_02132140[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 GPMenu_CTargetSelector_Dtor[];
extern u8 GPMenu_CTargetSelector_OnTouchStart[];
extern u8 GPMenu_CTargetSelector_DeletingDtor[];

u32 data_021320ec[5]                 = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021320cc, (u32) &data_0212fdac, 0x00000000,
                                        (u32) &data_02132140};
u32 GPMenu_CTargetSelector_vtable[9] = {(u32) &GPMenu_CTargetSelector_Dtor, (u32) &GPMenu_CTargetSelector_DeletingDtor,
                                        (u32) &IActorStylus_Update,         (u32) &CActorSprite_Draw,
                                        (u32) &CActorSprite_DrawOam,        (u32) &GPMenu_CTargetSelector_OnTouchStart,
                                        (u32) &IActorStylus_OnTouchMove,    (u32) &IActorStylus_OnTouchEnd,
                                        (u32) &IActorStylus_OnClick};
