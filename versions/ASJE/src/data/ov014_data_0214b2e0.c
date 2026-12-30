/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];
extern u8 data_ov014_0214b34c[];
extern u8 data_ov014_0214b37c[];

u32 data_ov014_0214b2e0[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_ov014_0214b34c};
u32 data_ov014_0214b2e8[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov014_0214b37c, (u32) &data_ov014_0214b2e0};
