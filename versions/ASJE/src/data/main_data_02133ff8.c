/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fca8[];
extern u8 data_0212fd0c[];
extern u8 data_02133fe0[];
extern u8 data_02134028[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02133ff8[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02133fe0, (u32) &data_0212fd0c};
u32 data_02134004[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02134028, (u32) &data_0212fca8, 0x00000000,
                        (u32) &data_02134004};
