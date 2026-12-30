/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02138c18[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 data_02138c94[];

u32 data_02138c38[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02138c94, (u32) &data_02138c18};
u32 data_02138c44[6] = {0x74397453, 0x5F657079, 0x6F666E69, 0x00000000, 0x00000000, (u32) &data_02138c18};
