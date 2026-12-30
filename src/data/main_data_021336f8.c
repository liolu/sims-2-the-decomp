#include "m2c.h"
extern u8 CInteractableChair_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableChair_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_021336f8[4] = {(u32) &CInteractableChair_Dtor_Thunk, (u32) &CInteractableChair_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
