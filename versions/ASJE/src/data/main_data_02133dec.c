/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IPocketable_CanUseFromPocket[];
extern u8 CPocketableFood_Dtor[];
extern u8 CPocketableFood_DeletingDtor[];
extern u8 CPocketableFood_UseFromPocket[];

u32 CPocketableFood_vtable[4] = {(u32) &CPocketableFood_Dtor, (u32) &CPocketableFood_DeletingDtor,
                                 (u32) &IPocketable_CanUseFromPocket, (u32) &CPocketableFood_UseFromPocket};
