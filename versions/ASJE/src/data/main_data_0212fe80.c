/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fdac[];
extern u8 data_0212fe68[];
extern u8 data_0212fe94[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_0212fe80[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_0212fe68};
u32 data_0212fe88[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0212fe94, (u32) &data_0212fdac};
