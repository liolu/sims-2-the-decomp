/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 SiClassTypeInfo_vtable[];
extern u8 data_ov003_02150510[];
extern u8 data_ov003_02150658[];

u32 data_ov003_02150640[1] = {0x00001F0C};
u32 data_ov003_02150644[2] = {0x05A40587, 0x05DE05C1};
u32 data_ov003_0215064c[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov003_02150658, (u32) &data_ov003_02150510};
