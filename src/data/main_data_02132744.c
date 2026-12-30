/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132730[];
extern u8 CMoodMeter_Update[];

u32 CMoodMeter_vtable[3] = {(u32) &CMoodMeter_Update, 0x00000000, (u32) &data_02132730};
