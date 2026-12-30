/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021349f4[];
extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CInteractableSlotMachine_DeletingDtor_Thunk[];
extern u8 CInteractableSlotMachine_Dtor_Thunk[];

u32 data_021349a0[6] = {(u32) &CInteractableSlotMachine_Dtor_Thunk,
                        (u32) &CInteractableSlotMachine_DeletingDtor_Thunk,
                        (u32) &IPocketable_CanUseFromPocket,
                        (u32) &IPocketable_UseFromPocket,
                        0x00000000,
                        (u32) &data_021349f4};
