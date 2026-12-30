/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];
extern u8 data_ov014_0214afac[];
extern u8 data_ov014_0214afdc[];

u32 data_ov014_0214af40[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_ov014_0214afac};
u32 data_ov014_0214af48[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov014_0214afdc, (u32) &data_ov014_0214af40};
