/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f8e8[];
extern u8 data_02133068[];
extern u8 data_021338d4[];
extern u8 VmiClassTypeInfo_vtable[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 IInteractableMonthly_GetActionText[];
extern u8 CInteractableDecorative_DeletingDtor[];
extern u8 CInteractableDecorative_Dtor[];
extern u8 CInteractableDecorative_DoAction[];

u32 data_021338f0[10] = {
    (u32) &VmiClassTypeInfo_vtable, (u32) &data_021338d4, 0x00000000, 0x00000002,          (u32) &data_02133068, 0x00000002,
    (u32) &data_0212f8e8,           0x00004C02,           0x00000000, (u32) &data_021338f0};
u32 CInteractableDecorative_vtable[11] = {(u32) &CInteractableDecorative_Dtor,
                                          (u32) &CInteractableDecorative_DeletingDtor,
                                          (u32) &IInteractable_GetIcon,
                                          (u32) &IInteractableMonthly_GetActionText,
                                          (u32) &IInteractable_IsActionEnabled,
                                          (u32) &CInteractableDecorative_DoAction,
                                          (u32) &IInteractable_OnStylusTap,
                                          (u32) &IInteractable_GetDefinition,
                                          (u32) &IInteractablePlaceable_OnPlaced,
                                          0xFFFFFFB4,
                                          (u32) &data_021338f0};
