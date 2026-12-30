/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f428[];
extern u8 CMenu_Dtor[];
extern u8 CMenu_DeletingDtor[];

u32 data_0212f4b8[3] = {0x00006425, 0x00000000, (u32) &data_0212f428};
u32 CMenu_vtable[5]  = {(u32) &CMenu_Dtor, (u32) &CMenu_DeletingDtor, 0x00000000, 0x00000000, 0x00000000};
