/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131a88[];
extern u8 CToolDetector_Use[];
extern u8 CToolDetector_CanUse[];

u32 CToolDetector_vtable[4] = {(u32) &CToolDetector_CanUse, (u32) &CToolDetector_Use, 0x00000000, (u32) &data_02131a88};
