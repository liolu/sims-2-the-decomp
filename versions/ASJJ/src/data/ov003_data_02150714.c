/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov003_0214f774[];
extern u8 data_ov003_0214f7f8[];
extern u8 data_ov003_0214f828[];
extern u8 data_ov003_0214f88c[];
extern u8 data_ov003_0214f8cc[];
extern u8 data_ov003_0214f90c[];
extern u8 data_ov003_0214facc[];
extern u8 data_ov003_0214fb24[];
extern u8 data_ov003_0214fee4[];
extern u8 data_ov003_0215017c[];
extern u8 data_ov003_0215025c[];
extern u8 data_ov003_0215033c[];
extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASim_Threads_Update[];
extern u8 CCreateASim_Threads_DeletingDtor[];
extern u8 CCreateASim_Threads_Dtor[];

u32 CCreateASim_Threads_vtable[4] = {(u32) &CCreateASim_Threads_Dtor, (u32) &CCreateASim_Threads_DeletingDtor,
                                     (u32) &CCreateASimMenu_Close, (u32) &CCreateASim_Threads_Update};
u32 data_ov003_02150724[6]        = {(u32) &data_ov003_0215017c, (u32) &data_ov003_0214fee4, (u32) &data_ov003_0214facc,
                                     (u32) &data_ov003_0214f88c, (u32) &data_ov003_0214f7f8, (u32) &data_ov003_0214f774};
u32 data_ov003_0215073c[9]        = {(u32) &data_ov003_0215033c,
                                     (u32) &data_ov003_0215025c,
                                     (u32) &data_ov003_0214fb24,
                                     (u32) &data_ov003_0214f8cc,
                                     (u32) &data_ov003_0214f828,
                                     (u32) &data_ov003_0214f90c,
                                     0x00000000,
                                     0x00000000,
                                     0x00000000};
