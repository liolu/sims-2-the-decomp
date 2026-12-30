/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131c80[];
extern u8 data_02131f3c[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02131f20[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131f3c, (u32) &data_02131c80};
u32 data_02131f2c[4] = {0x00000000, 0x00000000, 0x00000000, 0x00000001};
