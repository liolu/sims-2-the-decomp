/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov007_02149d20[];
extern u8 CLegalMenu_Dtor[];
extern u8 CLegalMenu_DeletingDtor[];
extern u8 CLegalMenu_Stop[];
extern u8 CLegalMenu_Update[];
extern u8 CLegalMenu_Start[];

u32 data_ov007_02149d2c[6] = {0x4C433031, 0x6C616765, 0x756E654D, 0x00000000, 0x00000000, (u32) &data_ov007_02149d20};
u32 CLegalMenu_vtable[7]   = {(u32) &CLegalMenu_Dtor,
                              (u32) &CLegalMenu_DeletingDtor,
                              (u32) &CLegalMenu_Start,
                              (u32) &CLegalMenu_Update,
                              (u32) &CLegalMenu_Stop,
                              0x00000000,
                              0x00000000};
