/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02133c88[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 IInteractablePlaceable_OnPlaced[];
extern u8 IInteractablePlaceable_DoAction[];
extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableDanceMachine_DeletingDtor_Thunk[];
extern u8 CInteractableDanceMachine_Dtor_Thunk[];
extern u8 CInteractableDanishDresser_DeletingDtor[];
extern u8 CInteractableDanishDresser_Dtor[];

u32 data_02133c14[6]                      = {(u32) &CInteractableDanceMachine_Dtor_Thunk,
                                             (u32) &CInteractableDanceMachine_DeletingDtor_Thunk,
                                             (u32) &IPocketable_CanUseFromPocket,
                                             (u32) &IPocketable_UseFromPocket,
                                             0x00000000,
                                             (u32) &data_02133c88};
u32 CInteractableDanishDresser_vtable[11] = {(u32) &CInteractableDanishDresser_Dtor,
                                             (u32) &CInteractableDanishDresser_DeletingDtor,
                                             (u32) &IInteractable_GetIcon,
                                             (u32) &IInteractable_GetActionText,
                                             (u32) &IInteractable_IsActionEnabled,
                                             (u32) &IInteractablePlaceable_DoAction,
                                             (u32) &IInteractable_OnStylusTap,
                                             (u32) &IInteractable_GetDefinition,
                                             (u32) &IInteractablePlaceable_OnPlaced,
                                             0xFFFFFFB4,
                                             (u32) &data_02133c88};
