/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f9ec[];
extern u8 data_0212faa8[];
extern u8 data_0212fad4[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_0212fac0[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_0212faa8};
u32 data_0212fac8[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0212fad4, (u32) &data_0212f9ec};
