/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASim_Confirm_Update[];
extern u8 CCreateASim_Confirm_DeletingDtor[];
extern u8 CCreateASim_Confirm_Dtor[];

u32 CCreateASim_Confirm_vtable[4] = {(u32) &CCreateASim_Confirm_Dtor, (u32) &CCreateASim_Confirm_DeletingDtor,
                                     (u32) &CCreateASimMenu_Close, (u32) &CCreateASim_Confirm_Update};
