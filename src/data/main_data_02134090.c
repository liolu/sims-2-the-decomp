#include "m2c.h"
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 CInteractableIck_Dtor[];
extern u8 IInteractable_GetActionText[];
extern u8 IInteractable_GetIcon[];
extern u8 CInteractableIck_DeletingDtor[];
extern u8 CInteractableIck_DoAction[];
extern u8 IInteractable_OnStylusTap[];
u32 CInteractableIck_vtable[8] = {(u32) &CInteractableIck_Dtor,         (u32) &CInteractableIck_DeletingDtor,
                                  (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                  (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableIck_DoAction,
                                  (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
