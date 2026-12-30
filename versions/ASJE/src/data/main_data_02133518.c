/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IPocketable_UseFromPocket[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CPocketableLipstick_Dtor[];
extern u8 CPocketableLipstick_DeletingDtor[];

u32 CPocketableLipstick_vtable[4] = {(u32) &CPocketableLipstick_Dtor, (u32) &CPocketableLipstick_DeletingDtor,
                                     (u32) &IPocketable_CanUseFromPocket, (u32) &IPocketable_UseFromPocket};
