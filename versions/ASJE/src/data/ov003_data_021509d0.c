/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CCreateASim_Hair_Update[];
extern u8 CCreateASim_Hair_Close[];
extern u8 CCreateASim_Hair_DeletingDtor[];
extern u8 CCreateASim_Hair_Dtor[];

u32 CCreateASim_Hair_vtable[4] = {(u32) &CCreateASim_Hair_Dtor, (u32) &CCreateASim_Hair_DeletingDtor,
                                  (u32) &CCreateASim_Hair_Close, (u32) &CCreateASim_Hair_Update};
