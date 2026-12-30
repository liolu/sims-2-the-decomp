/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131a08[];
extern u8 COptionsMenu_Dtor[];
extern u8 COptionsMenu_DeletingDtor[];
extern u8 COptionsMenu_Stop[];
extern u8 COptionsMenu_Update[];
extern u8 COptionsMenu_Start[];

u32 COptionsMenu_vtable[7] = {(u32) &COptionsMenu_Dtor,   (u32) &COptionsMenu_DeletingDtor, (u32) &COptionsMenu_Start,
                              (u32) &COptionsMenu_Update, (u32) &COptionsMenu_Stop,         0x00000000,
                              (u32) &data_02131a08};
