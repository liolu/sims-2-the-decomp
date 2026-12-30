/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov009_0214c100[];
extern u8 data_ov009_0214c174[];
extern u8 MD_Controller_Stop[];
extern u8 MD_Controller_Update[];
extern u8 MD_Controller_Start[];
extern u8 MD_Controller_DeletingDtor[];
extern u8 MD_Controller_Dtor[];

u32 data_ov009_0214c10c[6]  = {0x444D3331, 0x6E6F435F, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_ov009_0214c100};
u32 MD_Controller_vtable[7] = {(u32) &MD_Controller_Dtor,   (u32) &MD_Controller_DeletingDtor, (u32) &MD_Controller_Start,
                               (u32) &MD_Controller_Update, (u32) &MD_Controller_Stop,         0x00000000,
                               (u32) &data_ov009_0214c174};
