/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134f20[];
extern u8 data_02134f44[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_02134f30[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_02134f20};
u32 data_02134f38[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02134f44, (u32) &data_02134f30};
