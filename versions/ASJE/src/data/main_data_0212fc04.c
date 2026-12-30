/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fc78[];
extern u8 CModelAnimActor_Draw[];
extern u8 CModelAnimActor_UpdateCollision[];
extern u8 CModelAnimActor_Update[];
extern u8 CActorObject_DeletingDtor[];
extern u8 CActorObject_Dtor[];
extern u8 CInteractableTestPickup_DeletingDtor[];
extern u8 CInteractableTestPickup_Dtor[];
extern u8 IInteractable_GetIcon[];
extern u8 IInteractable_OnStylusTap[];
extern u8 CActorPhysics_SetAnimCollision[];
extern u8 IInteractable_DoAction[];
extern u8 IInteractable_GetDefinition[];
extern u8 IInteractable_IsActionEnabled[];
extern u8 IInteractable_GetActionText[];

u32 CActorObject_vtable[8]             = {(u32) &CActorObject_Dtor,
                                          (u32) &CActorObject_DeletingDtor,
                                          (u32) &CModelAnimActor_Update,
                                          (u32) &CModelAnimActor_Draw,
                                          (u32) &CActorPhysics_SetAnimCollision,
                                          (u32) &CModelAnimActor_UpdateCollision,
                                          0x00000000,
                                          (u32) &data_0212fc78};
u32 CInteractableTestPickup_vtable[10] = {(u32) &CInteractableTestPickup_Dtor,
                                          (u32) &CInteractableTestPickup_DeletingDtor,
                                          (u32) &IInteractable_GetIcon,
                                          (u32) &IInteractable_GetActionText,
                                          (u32) &IInteractable_IsActionEnabled,
                                          (u32) &IInteractable_DoAction,
                                          (u32) &IInteractable_OnStylusTap,
                                          (u32) &IInteractable_GetDefinition,
                                          0xFFFFFFE0,
                                          (u32) &data_0212fc78};
