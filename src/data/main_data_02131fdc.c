#include "m2c.h"
extern u8 data_02131f80[];
extern u8 CToolVacuum_CanUse[];
extern u8 CToolVacuum_Use[];
u32 CToolVacuum_vtable[4] = {(u32) &CToolVacuum_CanUse, (u32) &CToolVacuum_Use, 0x00000000, (u32) &data_02131f80};
