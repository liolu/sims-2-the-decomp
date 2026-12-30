#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130c0c[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130c00[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130c0c, (u32) &data_02130070};
