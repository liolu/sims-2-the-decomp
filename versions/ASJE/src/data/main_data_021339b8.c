/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableBubbler_DeletingDtor_Thunk[];
extern u8 CInteractableBubbler_Dtor_Thunk[];

u32 data_021339b8[4] = {(u32) &CInteractableBubbler_Dtor_Thunk, (u32) &CInteractableBubbler_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
