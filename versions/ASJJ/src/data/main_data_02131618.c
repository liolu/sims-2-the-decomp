/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f9ec[];
extern u8 data_02131654[];
extern u8 data_02131664[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_02131618[1] = {0xFFFFFFFF};
u32 data_0213161c[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_02131664};
u32 data_02131624[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131654, (u32) &data_0212f9ec};
