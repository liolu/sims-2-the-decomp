#include "m2c.h"
extern u8 data_ov014_0214b434[];
extern u8 CScreenStats_Draw[];
extern u8 CScreenStats_Open[];
u32 CScreenStats_vtable[4] = {(u32) &CScreenStats_Draw, (u32) &CScreenStats_Open, 0x00000000, (u32) &data_ov014_0214b434};
