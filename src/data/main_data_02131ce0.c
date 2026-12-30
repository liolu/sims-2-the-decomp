/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131b1c[];
extern u8 data_02131ccc[];
extern u8 data_02131d1c[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02131ce0[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131ccc, (u32) &data_02131b1c, 0x00000000,
                        (u32) &data_02131d1c};
