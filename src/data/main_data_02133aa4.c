/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fde8[];
extern u8 data_021327ac[];
extern u8 data_02133a8c[];
extern u8 VmiClassTypeInfo_vtable[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 CInteractableBubbler_DeletingDtor[];
extern u8 CInteractableBubbler_Dtor[];
extern u8 CInteractableBubbler_DoAction[];

u32 data_02133aa4[10] = {
    (u32) &VmiClassTypeInfo_vtable, (u32) &data_02133a8c, 0x00000000, 0x00000002,          (u32) &data_021327ac, 0x00000002,
    (u32) &data_0212fde8,           0x00004C02,           0x00000000, (u32) &data_02133aa4};
u32 CInteractableBubbler_vtable[11] = {(u32) &CInteractableBubbler_Dtor,
                                       (u32) &CInteractableBubbler_DeletingDtor,
                                       (u32) &IInteractable_GetIcon,
                                       (u32) &IInteractable_GetActionText,
                                       (u32) &IInteractable_IsActionEnabled,
                                       (u32) &CInteractableBubbler_DoAction,
                                       (u32) &IInteractable_OnStylusTap,
                                       (u32) &IInteractable_GetDefinition,
                                       (u32) &IInteractablePlaceable_OnPlaced,
                                       0xFFFFFFB4,
                                       (u32) &data_02133aa4};
