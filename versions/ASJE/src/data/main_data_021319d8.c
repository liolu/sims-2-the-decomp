/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fdac[];
extern u8 data_02131a14[];
extern u8 data_02131a24[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_021319d8[1] = {0xFFFFFFFF};
u32 data_021319dc[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_02131a24};
u32 data_021319e4[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131a14, (u32) &data_0212fdac};
