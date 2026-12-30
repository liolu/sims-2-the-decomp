/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CVacuumMGMenu_Dtor[];
extern u8 CVacuumMGMenu_DeletingDtor[];
extern u8 CVacuumMGMenu_Stop[];
extern u8 CVacuumMGMenu_Update[];
extern u8 CVacuumMGMenu_Start[];

u32 CVacuumMGMenu_vtable[5] = {(u32) &CVacuumMGMenu_Dtor, (u32) &CVacuumMGMenu_DeletingDtor, (u32) &CVacuumMGMenu_Start,
                               (u32) &CVacuumMGMenu_Update, (u32) &CVacuumMGMenu_Stop};
u32 data_ov017_0214c18c[21] = {0x0000210A, 0x0000210B, 0x0000210C, 0x0000210D, 0x0000210E, 0x0000210F, 0x00002110,
                               0x00002111, 0x00002112, 0x00002113, 0x00002114, 0x00002115, 0x00002116, 0x00002117,
                               0x00002118, 0x00002119, 0x0000211A, 0x0000211B, 0x0000211C, 0x00000000, 0x00000000};
