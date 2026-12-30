/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov013_0214af80[];
extern u8 CScratchPlayMenu_Dtor[];
extern u8 CScratchPlayMenu_DeletingDtor[];
extern u8 CScratchPlayMenu_Stop[];
extern u8 CScratchPlayMenu_Update[];
extern u8 CScratchPlayMenu_Start[];

u32 CScratchPlayMenu_vtable[7] = {(u32) &CScratchPlayMenu_Dtor,  (u32) &CScratchPlayMenu_DeletingDtor,
                                  (u32) &CScratchPlayMenu_Start, (u32) &CScratchPlayMenu_Update,
                                  (u32) &CScratchPlayMenu_Stop,  0x00000000,
                                  (u32) &data_ov013_0214af80};
