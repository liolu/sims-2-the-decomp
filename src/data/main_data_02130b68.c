#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130b74[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130b68[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130b74, (u32) &data_02130070};
