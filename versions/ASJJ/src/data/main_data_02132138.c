/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132108[];
extern u8 data_02132114[];
extern u8 GPMenu_CTabOptions_Dtor[];
extern u8 GPMenu_CTabOptions_DeletingDtor[];
extern u8 GPMenu_CTabOptions_Update[];
extern u8 GPMenu_CTabOptions_Close[];
extern u8 GPMenu_CTabOptions_Open[];
extern u8 GPMenu_CTabOptions_OnHide[];
extern u8 GPMenu_CTabOptions_OnShow[];

u32 data_02132138[8]             = {0x5047364E, 0x756E654D, 0x53433231, 0x646E756F,
                                    0x64696C53, 0x00457265, 0x00000000, (u32) &data_02132114};
u32 GPMenu_CTabOptions_vtable[9] = {(u32) &GPMenu_CTabOptions_Dtor,
                                    (u32) &GPMenu_CTabOptions_DeletingDtor,
                                    (u32) &GPMenu_CTabOptions_OnShow,
                                    (u32) &GPMenu_CTabOptions_OnHide,
                                    (u32) &GPMenu_CTabOptions_Open,
                                    (u32) &GPMenu_CTabOptions_Update,
                                    (u32) &GPMenu_CTabOptions_Close,
                                    0x00000000,
                                    (u32) &data_02132108};
