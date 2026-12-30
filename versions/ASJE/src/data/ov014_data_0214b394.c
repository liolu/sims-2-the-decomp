/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214b2f4[];
extern u8 CScreenStats_Open[];
extern u8 CScreenStats_Draw[];

u32 CScreenStats_vtable[4] = {(u32) &CScreenStats_Draw, (u32) &CScreenStats_Open, 0x00000000, (u32) &data_ov014_0214b2f4};
