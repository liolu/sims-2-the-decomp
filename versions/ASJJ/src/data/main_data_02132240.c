/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213220c[];
extern u8 data_02132260[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CNPCMoodMeter_Update[];

u32 CNPCMoodMeter_vtable[1] = {(u32) &CNPCMoodMeter_Update};
u32 data_02132244[3]        = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02132260, (u32) &data_0213220c};
