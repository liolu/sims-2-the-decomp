/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableTV_DeletingDtor_Thunk[];
extern u8 CInteractableTV_Dtor_Thunk[];

u32 data_02134aa0[4] = {(u32) &CInteractableTV_Dtor_Thunk, (u32) &CInteractableTV_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
