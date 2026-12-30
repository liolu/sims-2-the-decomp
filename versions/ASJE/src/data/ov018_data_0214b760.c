/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov018_0214b754[];
extern u8 CWatergunMGMenu_Dtor[];
extern u8 CWatergunMGMenu_DeletingDtor[];
extern u8 CWatergunMGMenu_Stop[];
extern u8 CWatergunMGMenu_Update[];
extern u8 CWatergunMGMenu_Start[];

u32 data_ov018_0214b760[7] = {
    0x57433531, 0x72657461, 0x4D6E7567, 0x6E654D47, 0x00000075, 0x00000000, (u32) &data_ov018_0214b754};
u32 CWatergunMGMenu_vtable[9] = {(u32) &CWatergunMGMenu_Dtor,
                                 (u32) &CWatergunMGMenu_DeletingDtor,
                                 (u32) &CWatergunMGMenu_Start,
                                 (u32) &CWatergunMGMenu_Update,
                                 (u32) &CWatergunMGMenu_Stop,
                                 0x00000000,
                                 0x00000000,
                                 0x00000000,
                                 0x00000000};
