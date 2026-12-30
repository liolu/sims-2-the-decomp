/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021325dc[];
extern u8 data_02132630[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CNPCMoodMeter_Update[];

u32 CNPCMoodMeter_vtable[1] = {(u32) &CNPCMoodMeter_Update};
u32 data_02132614[3]        = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02132630, (u32) &data_021325dc};
