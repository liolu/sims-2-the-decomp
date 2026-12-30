/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IVBlankProcess_DeletingDtor[];
extern u8 IVBlankProcess_Dtor[];

u32 IVBlankProcess_vtable[3] = {(u32) &IVBlankProcess_Dtor, (u32) &IVBlankProcess_DeletingDtor, 0x00000000};
