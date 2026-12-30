/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fdac[];
extern u8 data_02131ffc[];
extern u8 data_02132050[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 GPMenu_IGPTab_DeletingDtor[];
extern u8 GPMenu_IGPTab_Dtor[];

u32 data_0213200c[5]        = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131ffc, (u32) &data_0212fdac, 0x00000000,
                               (u32) &data_02132050};
u32 GPMenu_IGPTab_vtable[7] = {
    (u32) &GPMenu_IGPTab_Dtor, (u32) &GPMenu_IGPTab_DeletingDtor, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
