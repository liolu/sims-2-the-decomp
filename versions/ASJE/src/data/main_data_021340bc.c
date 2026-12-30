/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractablePainting_Dtor[];
extern u8 CInteractablePainting_DeletingDtor[];
extern u8 CInteractablePainting_OnStylusTap[];
extern u8 CInteractablePainting_DoAction[];
extern u8 CInteractablePainting_GetDefinition[];

u32 CInteractablePainting_vtable[8] = {
    (u32) &CInteractablePainting_Dtor,        (u32) &CInteractablePainting_DeletingDtor, (u32) &IInteractable_GetIcon,
    (u32) &IInteractable_GetActionText,       (u32) &IInteractable_IsActionEnabled,      (u32) &CInteractablePainting_DoAction,
    (u32) &CInteractablePainting_OnStylusTap, (u32) &CInteractablePainting_GetDefinition};
