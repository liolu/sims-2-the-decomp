/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov006_0214aab8[];
extern u8 CActorSprite_DrawOam[];
extern u8 CActorSprite_Draw[];
extern u8 IActorStylus_OnTouchEnd[];
extern u8 IActorStylus_OnTouchMove[];
extern u8 IActorStylus_OnClick[];
extern u8 IActorStylus_Update[];
extern u8 CActorGiftPocket_DeletingDtor[];
extern u8 CActorGiftPocket_Dtor[];
extern u8 CActorGiftPocket_OnTouchStart[];

u32 data_ov006_0214aa78[2]     = {0x00000000, (u32) &data_ov006_0214aab8};
u32 CActorGiftPocket_vtable[9] = {
    (u32) &CActorGiftPocket_Dtor,    (u32) &CActorGiftPocket_DeletingDtor, (u32) &IActorStylus_Update,
    (u32) &CActorSprite_Draw,        (u32) &CActorSprite_DrawOam,          (u32) &CActorGiftPocket_OnTouchStart,
    (u32) &IActorStylus_OnTouchMove, (u32) &IActorStylus_OnTouchEnd,       (u32) &IActorStylus_OnClick};
