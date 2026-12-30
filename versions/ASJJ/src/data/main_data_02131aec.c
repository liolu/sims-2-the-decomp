/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CToolWatergun_Use[];
extern u8 CToolWatergun_CanUse[];

u32 CToolWatergun_vtable[2] = {(u32) &CToolWatergun_CanUse, (u32) &CToolWatergun_Use};
