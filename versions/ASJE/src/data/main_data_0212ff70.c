/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212ff84[];
extern u8 data_0212ff90[];
extern u8 data_0212ffa0[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_0212ff70[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_0212ff90};
u32 data_0212ff78[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0212ffa0, (u32) &data_0212ff84};
