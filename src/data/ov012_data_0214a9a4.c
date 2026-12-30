/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov012_0214a998[];
extern u8 CRoomInfoMenu_Dtor[];
extern u8 CRoomInfoMenu_DeletingDtor[];
extern u8 CRoomInfoMenu_Stop[];
extern u8 CRoomInfoMenu_Update[];
extern u8 CRoomInfoMenu_Start[];

u32 data_ov012_0214a9a4[6]  = {0x52433331, 0x496D6F6F, 0x4D6F666E, 0x00756E65, 0x00000000, (u32) &data_ov012_0214a998};
u32 CRoomInfoMenu_vtable[9] = {(u32) &CRoomInfoMenu_Dtor,
                               (u32) &CRoomInfoMenu_DeletingDtor,
                               (u32) &CRoomInfoMenu_Start,
                               (u32) &CRoomInfoMenu_Update,
                               (u32) &CRoomInfoMenu_Stop,
                               0x00000000,
                               0x00000000,
                               0x00000000,
                               0x00000000};
