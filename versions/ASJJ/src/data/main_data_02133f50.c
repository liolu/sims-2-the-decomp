/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];
extern u8 CInteractableMusicKeyboard_Dtor[];
extern u8 CInteractableMusicKeyboard_DeletingDtor[];
extern u8 CInteractableMusicKeyboard_DoAction[];

u32 CInteractableMusicKeyboard_vtable[8] = {
    (u32) &CInteractableMusicKeyboard_Dtor, (u32) &CInteractableMusicKeyboard_DeletingDtor,
    (u32) &IInteractable_GetIcon,           (u32) &IInteractable_GetActionText,
    (u32) &IInteractable_IsActionEnabled,   (u32) &CInteractableMusicKeyboard_DoAction,
    (u32) &IInteractable_OnStylusTap,       (u32) &IInteractable_GetDefinition};
