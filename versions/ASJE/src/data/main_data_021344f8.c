/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableRatsuit_Dtor[];
extern u8 CInteractableRatsuit_DeletingDtor[];
extern u8 CInteractableRatsuit_DoAction[];

u32 CInteractableRatsuit_vtable[8] = {(u32) &CInteractableRatsuit_Dtor,     (u32) &CInteractableRatsuit_DeletingDtor,
                                      (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                      (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableRatsuit_DoAction,
                                      (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
