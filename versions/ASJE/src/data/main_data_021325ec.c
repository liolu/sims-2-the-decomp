/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021325dc[];
extern u8 data_02132640[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CHudDisplay_Update[];

u32 CHudDisplay_vtable[1] = {(u32) &CHudDisplay_Update};
u32 data_021325f0[5]      = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02132640, (u32) &data_021325dc, 0x00000000,
                             (u32) &data_021325dc};
