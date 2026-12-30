#include "m2c.h"
extern u8 data_ov014_0214b464[];
extern u8 CScreenAspirations_Draw[];
extern u8 CScreenAspirations_Open[];
u32 CScreenAspirations_vtable[4] = {(u32) &CScreenAspirations_Draw, (u32) &CScreenAspirations_Open, 0x00000000,
                                    (u32) &data_ov014_0214b464};
