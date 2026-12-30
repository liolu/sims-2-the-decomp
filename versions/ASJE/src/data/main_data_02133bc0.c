/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fca8[];
extern u8 data_0213343c[];
extern u8 data_02133ba4[];
extern u8 VmiClassTypeInfo_vtable[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 IInteractableMonthly_GetActionText[];
extern u8 CInteractableDanceMachine_DeletingDtor[];
extern u8 CInteractableDanceMachine_Dtor[];
extern u8 CInteractableDanceMachine_DoAction[];

u32 data_02133bc0[10] = {
    (u32) &VmiClassTypeInfo_vtable, (u32) &data_02133ba4, 0x00000000, 0x00000002,          (u32) &data_0213343c, 0x00000002,
    (u32) &data_0212fca8,           0x00004C02,           0x00000000, (u32) &data_02133bc0};
u32 CInteractableDanceMachine_vtable[11] = {(u32) &CInteractableDanceMachine_Dtor,
                                            (u32) &CInteractableDanceMachine_DeletingDtor,
                                            (u32) &IInteractable_GetIcon,
                                            (u32) &IInteractableMonthly_GetActionText,
                                            (u32) &IInteractable_IsActionEnabled,
                                            (u32) &CInteractableDanceMachine_DoAction,
                                            (u32) &IInteractable_OnStylusTap,
                                            (u32) &IInteractable_GetDefinition,
                                            (u32) &IInteractablePlaceable_OnPlaced,
                                            0xFFFFFFB4,
                                            (u32) &data_02133bc0};
