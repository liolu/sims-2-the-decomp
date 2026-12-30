#include "m2c.h"
extern u8 CScreenMain_Draw[];
extern u8 CScreenMain_Open[];
u32 CScreenMain_vtable[2] = {(u32) &CScreenMain_Draw, (u32) &CScreenMain_Open};
