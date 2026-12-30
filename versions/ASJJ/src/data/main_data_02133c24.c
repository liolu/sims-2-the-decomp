/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f8e8[];
extern u8 data_0212f94c[];
extern u8 data_02133c0c[];
extern u8 data_02133c54[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02133c24[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02133c0c, (u32) &data_0212f94c};
u32 data_02133c30[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02133c54, (u32) &data_0212f8e8, 0x00000000,
                        (u32) &data_02133c30};
