/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableCommanderNotGoon_Dtor[];
extern u8 CInteractableCommanderNotGoon_DeletingDtor[];
extern u8 CInteractableCommanderNotGoon_DoAction[];

u32 CInteractableCommanderNotGoon_vtable[8] = {(u32) &CInteractableCommanderNotGoon_Dtor,
                                               (u32) &CInteractableCommanderNotGoon_DeletingDtor,
                                               (u32) &IInteractable_GetIcon,
                                               (u32) &IInteractable_GetActionText,
                                               (u32) &IInteractable_IsActionEnabled,
                                               (u32) &CInteractableCommanderNotGoon_DoAction,
                                               (u32) &IInteractable_OnStylusTap,
                                               (u32) &IInteractable_GetDefinition};
