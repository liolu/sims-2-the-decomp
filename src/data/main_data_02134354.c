#include "m2c.h"
extern u8 CInteractableModBed_Dtor_Thunk[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableModBed_DeletingDtor_Thunk[];
extern u8 IPocketable_UseFromPocket[];
u32 data_02134354[4] = {(u32) &CInteractableModBed_Dtor_Thunk, (u32) &CInteractableModBed_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
