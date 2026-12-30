/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov003_0214fb14[];
extern u8 data_ov003_0214fb98[];
extern u8 data_ov003_0214fbc8[];
extern u8 data_ov003_0214fc2c[];
extern u8 data_ov003_0214fc6c[];
extern u8 data_ov003_0214fcac[];
extern u8 data_ov003_0214fe6c[];
extern u8 data_ov003_0214fec4[];
extern u8 data_ov003_02150284[];
extern u8 data_ov003_0215051c[];
extern u8 data_ov003_021505fc[];
extern u8 data_ov003_021506dc[];
extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASim_Threads_Update[];
extern u8 CCreateASim_Threads_DeletingDtor[];
extern u8 CCreateASim_Threads_Dtor[];

u32 CCreateASim_Threads_vtable[4] = {(u32) &CCreateASim_Threads_Dtor, (u32) &CCreateASim_Threads_DeletingDtor,
                                     (u32) &CCreateASimMenu_Close, (u32) &CCreateASim_Threads_Update};
u32 data_ov003_02150ac4[6]        = {(u32) &data_ov003_0215051c, (u32) &data_ov003_02150284, (u32) &data_ov003_0214fe6c,
                                     (u32) &data_ov003_0214fc2c, (u32) &data_ov003_0214fb98, (u32) &data_ov003_0214fb14};
u32 data_ov003_02150adc[9]        = {(u32) &data_ov003_021506dc,
                                     (u32) &data_ov003_021505fc,
                                     (u32) &data_ov003_0214fec4,
                                     (u32) &data_ov003_0214fc6c,
                                     (u32) &data_ov003_0214fbc8,
                                     (u32) &data_ov003_0214fcac,
                                     0x00000000,
                                     0x00000000,
                                     0x00000000};
