#include "m2c.h"
extern u8 CPocketableWrigglingChest_Dtor[];
extern u8 IPocketable_CanUseFromPocket[];
extern u8 CPocketableWrigglingChest_DeletingDtor[];
extern u8 IPocketable_UseFromPocket[];
u32 CPocketableWrigglingChest_vtable[4] = {(u32) &CPocketableWrigglingChest_Dtor,
                                           (u32) &CPocketableWrigglingChest_DeletingDtor, (u32) &IPocketable_CanUseFromPocket,
                                           (u32) &IPocketable_UseFromPocket};
