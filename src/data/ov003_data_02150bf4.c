#include "m2c.h"
extern u8 CCreateASim_Threads_Dtor[];
extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASim_Threads_DeletingDtor[];
extern u8 CCreateASim_Threads_Update[];
u32 CCreateASim_Threads_vtable[4] = {(u32) &CCreateASim_Threads_Dtor, (u32) &CCreateASim_Threads_DeletingDtor,
                                     (u32) &CCreateASimMenu_Close, (u32) &CCreateASim_Threads_Update};
