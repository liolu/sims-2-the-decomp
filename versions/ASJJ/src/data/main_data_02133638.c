/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02133610[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableCellphone_Dtor[];
extern u8 CInteractableCellphone_DeletingDtor[];
extern u8 CInteractableCellphone_DoAction[];

u32 CInteractableCellphone_vtable[10] = {(u32) &CInteractableCellphone_Dtor,
                                         (u32) &CInteractableCellphone_DeletingDtor,
                                         (u32) &IInteractable_GetIcon,
                                         (u32) &IInteractable_GetActionText,
                                         (u32) &IInteractable_IsActionEnabled,
                                         (u32) &CInteractableCellphone_DoAction,
                                         (u32) &IInteractable_OnStylusTap,
                                         (u32) &IInteractable_GetDefinition,
                                         0xFFFFFFE0,
                                         (u32) &data_02133610};
