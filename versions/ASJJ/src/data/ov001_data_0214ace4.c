/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov001_0214accc[];
extern u8 CBuildMenu_Dtor[];
extern u8 CBuildMenu_DeletingDtor[];
extern u8 CBuildMenu_Stop[];
extern u8 CBuildMenu_Update[];
extern u8 CBuildMenu_Start[];

u32 data_ov001_0214ace4[3] = {0x00000000, 0x00000000, (u32) &data_ov001_0214accc};
u32 CBuildMenu_vtable[7]   = {(u32) &CBuildMenu_Dtor,
                              (u32) &CBuildMenu_DeletingDtor,
                              (u32) &CBuildMenu_Start,
                              (u32) &CBuildMenu_Update,
                              (u32) &CBuildMenu_Stop,
                              0x00000000,
                              0x00000000};
