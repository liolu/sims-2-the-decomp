/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214b1c8[];
extern u8 data_ov014_0214b1d0[];
extern u8 data_ov014_0214b1d8[];
extern u8 data_ov014_0214b1e0[];
extern u8 CScreenMain_Open[];
extern u8 CScreenMain_Draw[];

u32 CScreenMain_vtable[2]  = {(u32) &CScreenMain_Draw, (u32) &CScreenMain_Open};
u32 data_ov014_0214b3ec[4] = {(u32) &data_ov014_0214b1e0, (u32) &data_ov014_0214b1d0, (u32) &data_ov014_0214b1c8,
                              (u32) &data_ov014_0214b1d8};
