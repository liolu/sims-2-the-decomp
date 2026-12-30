/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02138c38[];
extern u8 data_02138c44[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 ClassTypeInfo_vtable[];
extern u8 data_02138cd0[];
extern u8 dthandler[];

u32 data_02138c14[1] = {(u32) &dthandler};
u32 data_02138c18[2] = {(u32) &ClassTypeInfo_vtable, (u32) &data_02138c44};
u32 data_02138c20[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02138cd0, (u32) &data_02138c38};
