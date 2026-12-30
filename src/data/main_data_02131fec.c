#include "m2c.h"
extern u8 data_02131f98[];
extern u8 CToolDetector_CanUse[];
extern u8 CToolDetector_Use[];
u32 CToolDetector_vtable[4] = {(u32) &CToolDetector_CanUse, (u32) &CToolDetector_Use, 0x00000000, (u32) &data_02131f98};
