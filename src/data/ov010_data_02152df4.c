/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov010_02152de8[];
extern u8 data_ov010_02152e60[];
extern u8 CMooGooMonkey_Dtor[];
extern u8 CMooGooMonkey_DeletingDtor[];
extern u8 CMooGooMonkey_Stop[];
extern u8 CMooGooMonkey_Update[];
extern u8 CMooGooMonkey_Start[];

u32 data_ov010_02152df4[6]  = {0x4D433331, 0x6F476F6F, 0x6E6F4D6F, 0x0079656B, 0x00000000, (u32) &data_ov010_02152de8};
u32 CMooGooMonkey_vtable[7] = {(u32) &CMooGooMonkey_Dtor,   (u32) &CMooGooMonkey_DeletingDtor, (u32) &CMooGooMonkey_Start,
                               (u32) &CMooGooMonkey_Update, (u32) &CMooGooMonkey_Stop,         0x00000000,
                               (u32) &data_ov010_02152e60};
