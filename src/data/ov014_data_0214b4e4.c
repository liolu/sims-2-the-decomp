#include "m2c.h"
extern u8 CScreenSkills_Draw[];
extern u8 CScreenSkills_Open[];
u32 CScreenSkills_vtable[2] = {(u32) &CScreenSkills_Draw, (u32) &CScreenSkills_Open};
