#include "m2c.h"
extern u8 CInteractableDecorative_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableDecorative_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_02133e58[4] = {(u32) &CInteractableDecorative_Dtor_Thunk, (u32) &CInteractableDecorative_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
