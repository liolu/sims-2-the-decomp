/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213229c[];
extern u8 data_02133068[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 IInteractablePlaceable_Dtor[];
extern u8 IInteractablePlaceable_DeletingDtor[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 IInteractablePlaceable_DoAction[];

u32 data_02133074[8]                  = {0x49493032, 0x7265746E, 0x61746361, 0x4D656C62,
                                         0x68746E6F, 0x0000796C, 0x00000000, (u32) &data_0213229c};
u32 IInteractablePlaceable_vtable[11] = {(u32) &IInteractablePlaceable_Dtor,
                                         (u32) &IInteractablePlaceable_DeletingDtor,
                                         (u32) &IInteractable_GetIcon,
                                         (u32) &IInteractable_GetActionText,
                                         (u32) &IInteractable_IsActionEnabled,
                                         (u32) &IInteractablePlaceable_DoAction,
                                         (u32) &IInteractable_OnStylusTap,
                                         (u32) &IInteractable_GetDefinition,
                                         (u32) &IInteractablePlaceable_OnPlaced,
                                         0x00000000,
                                         (u32) &data_02133068};
