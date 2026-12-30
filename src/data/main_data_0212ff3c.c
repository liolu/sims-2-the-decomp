#include "m2c.h"
extern u8 CRegionCircle_Contains[];
extern u8 CRegionCircle_DeletingDtor[];
extern u8 CRegionCircle_Dtor[];
u32 CRegionCircle_vtable[3] = {(u32) &CRegionCircle_Dtor, (u32) &CRegionCircle_DeletingDtor, (u32) &CRegionCircle_Contains};
