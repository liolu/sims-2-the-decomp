#include "m2c.h"
extern u8 CCreateASim_Tan_Dtor[];
extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASim_Tan_DeletingDtor[];
extern u8 CCreateASim_Tan_Update[];
u32 CCreateASim_Tan_vtable[4] = {(u32) &CCreateASim_Tan_Dtor, (u32) &CCreateASim_Tan_DeletingDtor,
                                 (u32) &CCreateASimMenu_Close, (u32) &CCreateASim_Tan_Update};
