/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov004_0214a260[];
extern u8 CCheckInMenu_Dtor[];
extern u8 CCheckInMenu_DeletingDtor[];
extern u8 CCheckInMenu_Stop[];
extern u8 CCheckInMenu_Update[];
extern u8 CCheckInMenu_Start[];

u32 data_ov004_0214a26c[6] = {0x43433231, 0x6B636568, 0x654D6E49, 0x0000756E, 0x00000000, (u32) &data_ov004_0214a260};
u32 CCheckInMenu_vtable[7] = {(u32) &CCheckInMenu_Dtor,
                              (u32) &CCheckInMenu_DeletingDtor,
                              (u32) &CCheckInMenu_Start,
                              (u32) &CCheckInMenu_Update,
                              (u32) &CCheckInMenu_Stop,
                              0x00000000,
                              0x00000000};
