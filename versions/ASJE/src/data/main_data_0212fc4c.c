/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CInteractableTestPickup_DeletingDtor_Thunk[];
extern u8 CInteractableTestPickup_Dtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];

u32 data_0212fc4c[4] = {(u32) &CInteractableTestPickup_Dtor_Thunk, (u32) &CInteractableTestPickup_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
