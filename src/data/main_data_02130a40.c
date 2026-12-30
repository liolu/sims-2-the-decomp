#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130a4c[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130a40[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130a4c, (u32) &data_02130070};
