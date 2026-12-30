#include "m2c.h"
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 CInteractableNPC_Dtor[];
extern u8 CInteractableNPC_GetActionText[];
extern u8 IInteractable_GetIcon[];
extern u8 CInteractableNPC_DeletingDtor[];
extern u8 CInteractableNPC_DoAction[];
extern u8 IInteractable_OnStylusTap[];
u32 CInteractableNPC_vtable[8] = {(u32) &CInteractableNPC_Dtor,         (u32) &CInteractableNPC_DeletingDtor,
                                  (u32) &IInteractable_GetIcon,         (u32) &CInteractableNPC_GetActionText,
                                  (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableNPC_DoAction,
                                  (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
