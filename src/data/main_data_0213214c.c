/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212feec[];
extern u8 data_0213213c[];
extern u8 data_02132190[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 GPMenu_IGPTab_DeletingDtor[];
extern u8 GPMenu_IGPTab_Dtor[];

u32 data_0213214c[5]        = {(u32) &SiClassTypeInfo_vtable, (u32) &data_0213213c, (u32) &data_0212feec, 0x00000000,
                               (u32) &data_02132190};
u32 GPMenu_IGPTab_vtable[7] = {
    (u32) &GPMenu_IGPTab_Dtor, (u32) &GPMenu_IGPTab_DeletingDtor, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
