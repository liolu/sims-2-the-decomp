/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02133b54[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableIck_Dtor[];
extern u8 CInteractableIck_DeletingDtor[];
extern u8 CInteractableIck_DoAction[];

u32 data_02133b60[7] = {0x49433631, 0x7265746E, 0x61746361, 0x49656C62, 0x00006B63, 0x00000000, (u32) &data_02133b54};
u32 CInteractableIck_vtable[8] = {(u32) &CInteractableIck_Dtor,         (u32) &CInteractableIck_DeletingDtor,
                                  (u32) &IInteractable_GetIcon,         (u32) &IInteractable_GetActionText,
                                  (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableIck_DoAction,
                                  (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
