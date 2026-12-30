#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130f48[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130f3c[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130f48, (u32) &data_02130070};
