/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132050[];
extern u8 data_0213230c[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_021322f0[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0213230c, (u32) &data_02132050};
u32 data_021322fc[4] = {0x00000000, 0x00000000, 0x00000000, 0x00000001};
