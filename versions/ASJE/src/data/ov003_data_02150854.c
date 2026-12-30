/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov003_021507fc[];
extern u8 CCreateASim_Main_Dtor[];
extern u8 CCreateASim_Main_DeletingDtor[];
extern u8 CCreateASim_Main_Stop[];
extern u8 CCreateASim_Main_Update[];
extern u8 CCreateASim_Main_Start[];

u32 CCreateASim_Main_vtable[7] = {(u32) &CCreateASim_Main_Dtor,  (u32) &CCreateASim_Main_DeletingDtor,
                                  (u32) &CCreateASim_Main_Start, (u32) &CCreateASim_Main_Update,
                                  (u32) &CCreateASim_Main_Stop,  0x00000000,
                                  (u32) &data_ov003_021507fc};
