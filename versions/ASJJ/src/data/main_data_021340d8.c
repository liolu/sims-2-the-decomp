/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractablePyramid_Dtor[];
extern u8 CInteractablePyramid_DeletingDtor[];
extern u8 CInteractablePyramid_DoAction[];

u32 CInteractablePyramid_vtable[8] = {(u32) &CInteractablePyramid_Dtor,     (u32) &CInteractablePyramid_DeletingDtor,
                                      (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                      (u32) &IInteractable_IsActionEnabled, (u32) &CInteractablePyramid_DoAction,
                                      (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
