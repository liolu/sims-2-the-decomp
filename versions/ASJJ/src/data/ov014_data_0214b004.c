/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214af90[];
extern u8 CScreenSkills_Open[];
extern u8 CScreenSkills_Draw[];

u32 CScreenSkills_vtable[2] = {(u32) &CScreenSkills_Draw, (u32) &CScreenSkills_Open};
u32 data_ov014_0214b00c[6]  = {0x53433331, 0x65657263, 0x696B536E, 0x00736C6C, 0x00000000, (u32) &data_ov014_0214af90};
