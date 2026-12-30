/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f7e8[];
extern u8 data_0213188c[];
extern u8 data_02134bf8[];
extern u8 VmiClassTypeInfo_vtable[];

u32 data_02134c08[10] = {
    (u32) &VmiClassTypeInfo_vtable, (u32) &data_02134bf8, 0x00000000, 0x00000002,          (u32) &data_0212f7e8, 0x00000002,
    (u32) &data_0213188c,           0x00002402,           0x00000000, (u32) &data_02134c08};
