/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f8e8[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractableMonthly_Dtor[];
extern u8 IInteractableMonthly_DeletingDtor[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 IInteractableMonthly_DoAction[];
extern u8 IInteractableMonthly_GetActionText[];

u32 IInteractableMonthly_vtable[11] = {(u32) &IInteractableMonthly_Dtor,
                                       (u32) &IInteractableMonthly_DeletingDtor,
                                       (u32) &IInteractable_GetIcon,
                                       (u32) &IInteractableMonthly_GetActionText,
                                       (u32) &IInteractable_IsActionEnabled,
                                       (u32) &IInteractableMonthly_DoAction,
                                       (u32) &IInteractable_OnStylusTap,
                                       (u32) &IInteractable_GetDefinition,
                                       (u32) &IInteractablePlaceable_OnPlaced,
                                       0x00000000,
                                       (u32) &data_0212f8e8};
