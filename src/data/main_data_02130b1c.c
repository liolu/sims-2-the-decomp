#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130b28[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130b1c[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130b28, (u32) &data_02130070};
