/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021344e0[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_DoAction[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableSlotMachine_DeletingDtor_Thunk[];
extern u8 CInteractableSlotMachine_Dtor_Thunk[];
extern u8 CInteractableStatPanel_Dtor[];
extern u8 CInteractableStatPanel_DeletingDtor[];

u32 data_0213448c[6]                 = {(u32) &CInteractableSlotMachine_Dtor_Thunk,
                                        (u32) &CInteractableSlotMachine_DeletingDtor_Thunk,
                                        (u32) &IPocketable_CanUseFromPocket,
                                        (u32) &IPocketable_UseFromPocket,
                                        0x00000000,
                                        (u32) &data_021344e0};
u32 CInteractableStatPanel_vtable[8] = {(u32) &CInteractableStatPanel_Dtor,   (u32) &CInteractableStatPanel_DeletingDtor,
                                        (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                        (u32) &IInteractable_IsActionEnabled, (u32) &IInteractable_DoAction,
                                        (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
