/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02133504[];
extern u8 IPocketable_DeletingDtor[];
extern u8 IPocketable_Dtor[];
extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];

u32 IPocketable_vtable[6] = {(u32) &IPocketable_Dtor,
                             (u32) &IPocketable_DeletingDtor,
                             (u32) &IPocketable_CanUseFromPocket,
                             (u32) &IPocketable_UseFromPocket,
                             0x00000000,
                             (u32) &data_02133504};
