/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131c6c[];
extern u8 data_02131c94[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_02131c80[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_02131c6c};
u32 data_02131c88[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131c94, (u32) &data_02131c80};
