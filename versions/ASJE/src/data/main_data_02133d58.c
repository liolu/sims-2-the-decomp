/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableEgyptStatue_Dtor[];
extern u8 CInteractableEgyptStatue_DeletingDtor[];
extern u8 CInteractableEgyptStatue_DoAction[];
extern u8 CInteractableEgyptStatue_GetDefinition[];

u32 CInteractableEgyptStatue_vtable[8] = {(u32) &CInteractableEgyptStatue_Dtor, (u32) &CInteractableEgyptStatue_DeletingDtor,
                                          (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                          (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableEgyptStatue_DoAction,
                                          (u32) &IInteractable_OnStylusTap,     (u32) &CInteractableEgyptStatue_GetDefinition};
