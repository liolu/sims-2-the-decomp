/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov003_021508b0[];
extern u8 CCreateASim_Stop[];
extern u8 CCreateASim_Update[];
extern u8 CCreateASim_Start[];
extern u8 CCreateASim_DeletingDtor[];
extern u8 CCreateASim_Dtor[];

u32 CCreateASim_vtable[7] = {(u32) &CCreateASim_Dtor,   (u32) &CCreateASim_DeletingDtor, (u32) &CCreateASim_Start,
                             (u32) &CCreateASim_Update, (u32) &CCreateASim_Stop,         0x00000000,
                             (u32) &data_ov003_021508b0};
