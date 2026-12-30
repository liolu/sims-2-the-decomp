/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02133f70[];
extern u8 data_02133ff8[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 CInteractableGoon_Dtor[];
extern u8 CInteractableGoon_DeletingDtor[];
extern u8 CInteractableGoon_DoAction[];
extern u8 CInteractableGoon_GetActionText[];

u32 data_02133f7c[7] = {0x49433731, 0x7265746E, 0x61746361, 0x47656C62, 0x006E6F6F, 0x00000000, (u32) &data_02133f70};
u32 CInteractableGoon_vtable[10] = {(u32) &CInteractableGoon_Dtor,
                                    (u32) &CInteractableGoon_DeletingDtor,
                                    (u32) &IInteractable_GetIcon,
                                    (u32) &CInteractableGoon_GetActionText,
                                    (u32) &IInteractable_IsActionEnabled,
                                    (u32) &CInteractableGoon_DoAction,
                                    (u32) &IInteractable_OnStylusTap,
                                    (u32) &IInteractable_GetDefinition,
                                    0x00000000,
                                    (u32) &data_02133ff8};
