/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActor_Draw[];
extern u8 CActor_DeletingDtor[];
extern u8 CActor_Dtor[];

u32 CActor_vtable[4] = {(u32) &CActor_Dtor, (u32) &CActor_DeletingDtor, 0x00000000, (u32) &CActor_Draw};
