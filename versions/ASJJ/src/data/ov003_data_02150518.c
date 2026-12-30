/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 SiClassTypeInfo_vtable[];
extern u8 data_ov003_02150510[];
extern u8 data_ov003_0215052c[];

u32 data_ov003_02150518[2] = {0x16921638, 0x16BF1665};
u32 data_ov003_02150520[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov003_0215052c, (u32) &data_ov003_02150510};
