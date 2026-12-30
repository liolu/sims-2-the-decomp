/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f500[];
extern u8 data_0212f6d8[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_0212f6c4[2] = {0x04830482, 0x04850484};
u32 data_0212f6cc[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0212f6d8, (u32) &data_0212f500};
