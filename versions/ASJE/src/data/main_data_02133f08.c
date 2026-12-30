/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableFurnace_Dtor[];
extern u8 CInteractableFurnace_DeletingDtor[];
extern u8 CInteractableFurnace_DoAction[];
extern u8 CInteractableFurnace_GetDefinition[];

u32 CInteractableFurnace_vtable[8] = {(u32) &CInteractableFurnace_Dtor,     (u32) &CInteractableFurnace_DeletingDtor,
                                      (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                      (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableFurnace_DoAction,
                                      (u32) &IInteractable_OnStylusTap,     (u32) &CInteractableFurnace_GetDefinition};
