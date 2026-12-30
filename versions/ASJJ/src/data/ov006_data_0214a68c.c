/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov006_0214a680[];
extern u8 data_ov006_0214a6f8[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CGiveGiftMenu_Dtor[];
extern u8 CGiveGiftMenu_DeletingDtor[];
extern u8 CGiveGiftMenu_Stop[];
extern u8 CActorGiftPocket_DeletingDtor[];
extern u8 CGiveGiftMenu_Update[];
extern u8 CGiveGiftMenu_Start[];
extern u8 CActorGiftPocket_Dtor[];
extern u8 CActorGiftPocket_OnTouchStart[];

u32 data_ov006_0214a68c[6]     = {0x47433331, 0x47657669, 0x4D746669, 0x00756E65, 0x00000000, (u32) &data_ov006_0214a680};
u32 CGiveGiftMenu_vtable[7]    = {(u32) &CGiveGiftMenu_Dtor,   (u32) &CGiveGiftMenu_DeletingDtor, (u32) &CGiveGiftMenu_Start,
                                  (u32) &CGiveGiftMenu_Update, (u32) &CGiveGiftMenu_Stop,         0x00000000,
                                  (u32) &data_ov006_0214a6f8};
u32 CActorGiftPocket_vtable[9] = {
    (u32) &CActorGiftPocket_Dtor,    (u32) &CActorGiftPocket_DeletingDtor, (u32) &IActorStylus_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,          (u32) &CActorGiftPocket_OnTouchStart,
    (u32) &IActorStylus_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,       (u32) &IActorStylus_OnClick};
