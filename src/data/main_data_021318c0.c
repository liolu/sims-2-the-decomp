#include "m2c.h"
extern u8 data_021300b0[];
extern u8 Screen_SetMainBrightness[];
extern u8 Screen_SetSubBrightness[];
u32 data_021318c0[4] = {(u32) &Screen_SetMainBrightness, (u32) &Screen_SetSubBrightness, 0x00000000, (u32) &data_021300b0};
