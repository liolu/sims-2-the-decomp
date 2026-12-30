/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021314e0[];
extern u8 data_021314f4[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_021314cc[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_021314e0};
u32 data_021314d4[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021314f4, (u32) &data_021314cc};
