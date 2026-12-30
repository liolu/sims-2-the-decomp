#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130efc[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130ef0[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130efc, (u32) &data_02130070};
