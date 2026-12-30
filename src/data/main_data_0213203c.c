/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132014[];
extern u8 GPMenu_CCore_DeletingDtor[];
extern u8 GPMenu_CCore_Dtor[];
extern u8 GPMenu_CCore_OnVBlank[];
extern u8 GPMenu_CCore_Stop[];
extern u8 GPMenu_CCore_Update[];
extern u8 GPMenu_CCore_Start[];

u32 GPMenu_CCore_vtable[8] = {(u32) &GPMenu_CCore_Dtor,
                              (u32) &GPMenu_CCore_DeletingDtor,
                              (u32) &GPMenu_CCore_Start,
                              (u32) &GPMenu_CCore_Update,
                              (u32) &GPMenu_CCore_Stop,
                              (u32) &GPMenu_CCore_OnVBlank,
                              0xFFFFFFDC,
                              (u32) &data_02132014};
