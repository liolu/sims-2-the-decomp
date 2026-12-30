/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134b5c[];
extern u8 data_02134bb4[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02134ba8[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02134bb4, (u32) &data_02134b5c};
