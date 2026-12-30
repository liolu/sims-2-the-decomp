#include "m2c.h"
extern u8 CToolWatergun_CanUse[];
extern u8 CToolWatergun_Use[];
u32 CToolWatergun_vtable[2] = {(u32) &CToolWatergun_CanUse, (u32) &CToolWatergun_Use};
