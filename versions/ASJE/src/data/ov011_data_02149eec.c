/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f7e8[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 data_ov011_02149ee0[];
extern u8 CNoteMenu_Dtor[];
extern u8 CNoteMenu_DeletingDtor[];
extern u8 CNoteMenu_Stop[];
extern u8 CNoteMenu_Update[];
extern u8 CNoteMenu_Start[];

u32 data_ov011_02149eec[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_ov011_02149ee0, (u32) &data_0212f7e8, 0x00000000,
                              (u32) &data_ov011_02149eec};
u32 CNoteMenu_vtable[8]    = {(u32) &CNoteMenu_Dtor,
                              (u32) &CNoteMenu_DeletingDtor,
                              (u32) &CNoteMenu_Start,
                              (u32) &CNoteMenu_Update,
                              (u32) &CNoteMenu_Stop,
                              0x00000000,
                              0x00000000,
                              0x00000000};
