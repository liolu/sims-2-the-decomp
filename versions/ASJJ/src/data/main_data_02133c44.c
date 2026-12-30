/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPocketableGrowthPotion_Dtor[];
extern u8 CPocketableGrowthPotion_DeletingDtor[];
extern u8 CPocketableGrowthPotion_UseFromPocket[];
extern u8 CPocketableGrowthPotion_CanUseFromPocket[];

u32 CPocketableGrowthPotion_vtable[4] = {(u32) &CPocketableGrowthPotion_Dtor, (u32) &CPocketableGrowthPotion_DeletingDtor,
                                         (u32) &CPocketableGrowthPotion_CanUseFromPocket,
                                         (u32) &CPocketableGrowthPotion_UseFromPocket};
