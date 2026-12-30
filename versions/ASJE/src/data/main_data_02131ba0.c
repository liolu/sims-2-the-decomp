/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021319dc[];
extern u8 data_02131b8c[];
extern u8 data_02131bdc[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02131ba0[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131b8c, (u32) &data_021319dc, 0x00000000,
                        (u32) &data_02131bdc};
