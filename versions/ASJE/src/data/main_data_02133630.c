/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 CInteractableCountable_Dtor[];
extern u8 CInteractableCountable_DeletingDtor[];
extern u8 CInteractableCountable_DoAction[];
extern u8 CInteractableCountable_IsActionEnabled[];
extern u8 CInteractableCountable_GetActionText[];

u32 CInteractableCountable_vtable[8] = {(u32) &CInteractableCountable_Dtor,
                                        (u32) &CInteractableCountable_DeletingDtor,
                                        (u32) &IInteractable_GetIcon,
                                        (u32) &CInteractableCountable_GetActionText,
                                        (u32) &CInteractableCountable_IsActionEnabled,
                                        (u32) &CInteractableCountable_DoAction,
                                        (u32) &IInteractable_OnStylusTap,
                                        (u32) &IInteractable_GetDefinition};
