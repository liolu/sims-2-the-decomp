#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130e18[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130e0c[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130e18, (u32) &data_02130070};
