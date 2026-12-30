#include "m2c.h"
extern u8 CInteractableComputer_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableComputer_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_02133bf0[4] = {(u32) &CInteractableComputer_Dtor_Thunk, (u32) &CInteractableComputer_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
