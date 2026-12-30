/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213203c[];
extern u8 data_02132064[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_02132050[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_0213203c};
u32 data_02132058[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02132064, (u32) &data_02132050};
