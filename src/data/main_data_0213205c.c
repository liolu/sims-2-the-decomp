/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021320b0[];
extern u8 GPMenu_CCore_DeletingDtor_Thunk[];
extern u8 GPMenu_CCore_OnVBlank_Thunk[];
extern u8 GPMenu_CCore_Dtor_Thunk[];

u32 data_0213205c[5] = {(u32) &GPMenu_CCore_Dtor_Thunk, (u32) &GPMenu_CCore_DeletingDtor_Thunk,
                        (u32) &GPMenu_CCore_OnVBlank_Thunk, 0x00000000, (u32) &data_021320b0};
