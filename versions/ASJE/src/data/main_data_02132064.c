/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02132058[];
extern u8 data_021320ec[];
extern u8 GPMenu_CTabInteract_Dtor[];
extern u8 GPMenu_CTabInteract_DeletingDtor[];
extern u8 GPMenu_CTabInteract_Update[];
extern u8 GPMenu_CTabInteract_Close[];
extern u8 GPMenu_CTabInteract_Open[];
extern u8 GPMenu_CTabInteract_OnHide[];
extern u8 GPMenu_CTabInteract_OnShow[];

u32 data_02132064[8]              = {0x5047364E, 0x756E654D, 0x54433231, 0x6E496261,
                                     0x61726574, 0x00457463, 0x00000000, (u32) &data_02132058};
u32 GPMenu_CTabInteract_vtable[9] = {(u32) &GPMenu_CTabInteract_Dtor,
                                     (u32) &GPMenu_CTabInteract_DeletingDtor,
                                     (u32) &GPMenu_CTabInteract_OnShow,
                                     (u32) &GPMenu_CTabInteract_OnHide,
                                     (u32) &GPMenu_CTabInteract_Open,
                                     (u32) &GPMenu_CTabInteract_Update,
                                     (u32) &GPMenu_CTabInteract_Close,
                                     0x00000000,
                                     (u32) &data_021320ec};
