/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021318a0[];
extern u8 data_021318b4[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];

u32 data_0213188c[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_021318a0};
u32 data_02131894[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021318b4, (u32) &data_0213188c};
