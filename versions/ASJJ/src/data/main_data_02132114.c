/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131c80[];
extern u8 data_02132120[];
extern u8 SiClassTypeInfo_vtable[];

u32 data_02132114[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02132120, (u32) &data_02131c80};
