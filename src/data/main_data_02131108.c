#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02131114[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02131108[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131114, (u32) &data_02130070};
