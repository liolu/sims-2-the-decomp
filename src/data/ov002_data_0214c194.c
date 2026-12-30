#include "m2c.h"
extern u8 CBuyMenu_Dtor[];
extern u8 CBuyMenu_DeletingDtor[];
extern u8 CBuyMenu_Start[];
extern u8 CBuyMenu_Update[];
extern u8 CBuyMenu_Stop[];
u32 CBuyMenu_vtable[5] = {(u32) &CBuyMenu_Dtor, (u32) &CBuyMenu_DeletingDtor, (u32) &CBuyMenu_Start, (u32) &CBuyMenu_Update,
                          (u32) &CBuyMenu_Stop};
