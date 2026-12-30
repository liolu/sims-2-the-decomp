/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fca8[];
extern u8 data_02133564[];
extern u8 data_021335e0[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_DoAction[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableChair_DeletingDtor[];
extern u8 CInteractableChair_Dtor[];

u32 data_0213357c[5]              = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02133564, (u32) &data_0212fca8, 0x00000000,
                                     (u32) &data_021335e0};
u32 CInteractableChair_vtable[10] = {(u32) &CInteractableChair_Dtor,
                                     (u32) &CInteractableChair_DeletingDtor,
                                     (u32) &IInteractable_GetIcon,
                                     (u32) &IInteractable_GetActionText,
                                     (u32) &IInteractable_IsActionEnabled,
                                     (u32) &IInteractable_DoAction,
                                     (u32) &IInteractable_OnStylusTap,
                                     (u32) &IInteractable_GetDefinition,
                                     0xFFFFFFE0,
                                     (u32) &data_021335e0};
