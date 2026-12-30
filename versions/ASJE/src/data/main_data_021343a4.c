/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134398[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 CInteractableNPC_Dtor[];
extern u8 CInteractableNPC_DeletingDtor[];
extern u8 CInteractableNPC_DoAction[];
extern u8 CInteractableNPC_GetActionText[];

u32 data_021343a4[7] = {0x49433631, 0x7265746E, 0x61746361, 0x4E656C62, 0x00004350, 0x00000000, (u32) &data_02134398};
u32 CInteractableNPC_vtable[8] = {(u32) &CInteractableNPC_Dtor,         (u32) &CInteractableNPC_DeletingDtor,
                                  (u32) &IInteractable_GetIcon,         (u32) &CInteractableNPC_GetActionText,
                                  (u32) &IInteractable_IsActionEnabled, (u32) &CInteractableNPC_DoAction,
                                  (u32) &IInteractable_OnStylusTap,     (u32) &IInteractable_GetDefinition};
