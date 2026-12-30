/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021326b0[];
extern u8 IHBlankEffect_Dtor[];
extern u8 IHBlankEffect_DeletingDtor[];
extern u8 IHBlankEffect_UpdateTable[];

u32 IHBlankEffect_vtable[6] = {
    (u32) &IHBlankEffect_Dtor, (u32) &IHBlankEffect_DeletingDtor, 0x00000000, (u32) &IHBlankEffect_UpdateTable, 0x00000000,
    (u32) &data_021326b0};
