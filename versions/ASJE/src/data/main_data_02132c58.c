/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CScene_DeletingDtor[];
extern u8 CScene_Dtor[];

u32 CScene_vtable[2] = {(u32) &CScene_Dtor, (u32) &CScene_DeletingDtor};
u32 data_02132c60[3] = {0x00000003, 0x00000000, 0x00000000};
