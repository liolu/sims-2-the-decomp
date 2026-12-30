/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f8e8[];
extern u8 data_0213229c[];
extern u8 data_02133a78[];
extern u8 VmiClassTypeInfo_vtable[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 CInteractableFridge_DeletingDtor[];
extern u8 CInteractableFridge_Dtor[];
extern u8 CInteractableFridge_DoAction[];

u32 data_02133a90[10] = {
    (u32) &VmiClassTypeInfo_vtable, (u32) &data_02133a78, 0x00000000, 0x00000002,          (u32) &data_0213229c, 0x00000002,
    (u32) &data_0212f8e8,           0x00004C02,           0x00000000, (u32) &data_02133a90};
u32 CInteractableFridge_vtable[11] = {(u32) &CInteractableFridge_Dtor,
                                      (u32) &CInteractableFridge_DeletingDtor,
                                      (u32) &IInteractable_GetIcon,
                                      (u32) &IInteractable_GetActionText,
                                      (u32) &IInteractable_IsActionEnabled,
                                      (u32) &CInteractableFridge_DoAction,
                                      (u32) &IInteractable_OnStylusTap,
                                      (u32) &IInteractable_GetDefinition,
                                      (u32) &IInteractablePlaceable_OnPlaced,
                                      0xFFFFFFB4,
                                      (u32) &data_02133a90};
