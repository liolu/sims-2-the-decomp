#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130e60[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130e54[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130e60, (u32) &data_02130070};
