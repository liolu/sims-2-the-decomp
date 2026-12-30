/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CRegionBox_Dtor[];
extern u8 CRegionBox_DeletingDtor[];
extern u8 CRegionBox_Contains[];

u32 CRegionBox_vtable[3] = {(u32) &CRegionBox_Dtor, (u32) &CRegionBox_DeletingDtor, (u32) &CRegionBox_Contains};
