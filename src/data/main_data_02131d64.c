#include "m2c.h"
extern u8 data_02130020[];
extern u8 data_02131d54[];
extern u8 SiClassTypeInfo_vtable[];
u32 data_02131d64[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131d54, (u32) &data_02130020};
