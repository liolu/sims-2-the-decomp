/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fe38[];
extern u8 data_0212fe80[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_0212fe48[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0212fe38, (u32) &data_0212fe80, 0x00000000,
                        (u32) &data_0212fe80};
