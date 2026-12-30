#include "m2c.h"
extern u8 CInteractableToilet_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableToilet_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_02134a6c[4] = {(u32) &CInteractableToilet_Dtor_Thunk, (u32) &CInteractableToilet_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
