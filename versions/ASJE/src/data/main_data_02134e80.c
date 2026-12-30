/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f7e8[];
extern u8 data_02134e98[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CMusicSaveMenu_OnPopupResult_Thunk[];

u32 data_02134e80[1] = {(u32) &CMusicSaveMenu_OnPopupResult_Thunk};
u32 data_02134e84[2] = {0x02000201, 0x00000100};
u32 data_02134e8c[3] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02134e98, (u32) &data_0212f7e8};
