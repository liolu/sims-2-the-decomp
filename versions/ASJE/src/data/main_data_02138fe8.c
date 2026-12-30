/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213900c[];
extern u8 data_02139018[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];
extern u8 data_021390a4[];
extern u8 dthandler[];

u32 data_02138fe8[1] = {(u32) &dthandler};
u32 data_02138fec[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_02139018};
u32 data_02138ff4[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021390a4, (u32) &data_0213900c};
