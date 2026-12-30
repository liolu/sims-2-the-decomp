/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214b318[];
extern u8 CScreenHotel_Open[];
extern u8 CScreenHotel_Draw[];

u32 CScreenHotel_vtable[4] = {(u32) &CScreenHotel_Draw, (u32) &CScreenHotel_Open, 0x00000000, (u32) &data_ov014_0214b318};
