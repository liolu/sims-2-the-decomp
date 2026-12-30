#include "m2c.h"
extern u8 data_02130070[];
extern u8 data_02130fdc[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02130fd0[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02130fdc, (u32) &data_02130070};
