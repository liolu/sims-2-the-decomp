#include "m2c.h"
extern u8 CCreateASim_Name_Dtor[];
extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASim_Name_DeletingDtor[];
extern u8 CCreateASim_Name_Update[];
u32 CCreateASim_Name_vtable[4] = {(u32) &CCreateASim_Name_Dtor, (u32) &CCreateASim_Name_DeletingDtor,
                                  (u32) &CCreateASimMenu_Close, (u32) &CCreateASim_Name_Update};
