#include "m2c.h"
extern u8 CInteractableCellphone_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableCellphone_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_02133b74[4] = {(u32) &CInteractableCellphone_Dtor_Thunk, (u32) &CInteractableCellphone_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
