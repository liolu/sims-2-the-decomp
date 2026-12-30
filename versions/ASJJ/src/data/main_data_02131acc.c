/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131a70[];
extern u8 CToolVacuum_Use[];
extern u8 CToolVacuum_CanUse[];

u32 CToolVacuum_vtable[4] = {(u32) &CToolVacuum_CanUse, (u32) &CToolVacuum_Use, 0x00000000, (u32) &data_02131a70};
