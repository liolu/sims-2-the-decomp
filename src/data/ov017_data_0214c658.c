#include "m2c.h"
extern u8 CVacuumMGMenu_Dtor[];
extern u8 CVacuumMGMenu_DeletingDtor[];
extern u8 CVacuumMGMenu_Start[];
extern u8 CVacuumMGMenu_Update[];
extern u8 CVacuumMGMenu_Stop[];
u32 CVacuumMGMenu_vtable[5] = {(u32) &CVacuumMGMenu_Dtor, (u32) &CVacuumMGMenu_DeletingDtor, (u32) &CVacuumMGMenu_Start,
                               (u32) &CVacuumMGMenu_Update, (u32) &CVacuumMGMenu_Stop};
