#include "m2c.h"
extern u8 CInteractableTestPickup_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableTestPickup_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_0212fd8c[4] = {(u32) &CInteractableTestPickup_Dtor_Thunk, (u32) &CInteractableTestPickup_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
