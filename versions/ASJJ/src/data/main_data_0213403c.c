/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 CInteractablePileOfMoney_Dtor[];
extern u8 CInteractablePileOfMoney_DeletingDtor[];
extern u8 CInteractablePileOfMoney_DoAction[];
extern u8 CInteractablePileOfMoney_GetActionText[];

u32 CInteractablePileOfMoney_vtable[8] = {(u32) &CInteractablePileOfMoney_Dtor, (u32) &CInteractablePileOfMoney_DeletingDtor,
                                          (u32) &IInteractable_GetIcon,         (u32) &CInteractablePileOfMoney_GetActionText,
                                          (u32) &IInteractable_IsActionEnabled, (u32) &CInteractablePileOfMoney_DoAction,
                                          (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
