/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f8d8[];
extern u8 data_0212f930[];
extern u8 ClassTypeInfo_vtable[];
extern u8 CInteractableTakeable_Dtor[];
extern u8 CInteractableTakeable_DeletingDtor[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_DoAction[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];

u32 data_0212f8e8[4]                = {(u32) &ClassTypeInfo_vtable, (u32) &data_0212f8d8, 0x00000000, (u32) &data_0212f930};
u32 CInteractableTakeable_vtable[8] = {(u32) &CInteractableTakeable_Dtor,    (u32) &CInteractableTakeable_DeletingDtor,
                                       (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                       (u32) &IInteractable_IsActionEnabled, (u32) &IInteractable_DoAction,
                                       (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
