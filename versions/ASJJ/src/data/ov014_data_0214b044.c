/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214ae20[];
extern u8 data_ov014_0214ae28[];
extern u8 data_ov014_0214ae30[];
extern u8 data_ov014_0214ae38[];
extern u8 CScreenMain_Open[];
extern u8 CScreenMain_Draw[];

u32 CScreenMain_vtable[2]  = {(u32) &CScreenMain_Draw, (u32) &CScreenMain_Open};
u32 data_ov014_0214b04c[4] = {(u32) &data_ov014_0214ae38, (u32) &data_ov014_0214ae28, (u32) &data_ov014_0214ae20,
                              (u32) &data_ov014_0214ae30};
