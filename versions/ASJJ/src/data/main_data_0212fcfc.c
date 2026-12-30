/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fcf0[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CKillController_Dtor[];
extern u8 CKillController_DeletingDtor[];
extern u8 CKillController_GetParams[];
extern u8 CKillController_Update[];
extern u8 CKillController_SetParams[];

u32 data_0212fcfc[7]          = {0x4B433531, 0x436C6C69, 0x72746E6F, 0x656C6C6F, 0x00000072, 0x00000000, (u32) &data_0212fcf0};
u32 CKillController_vtable[8] = {(u32) &CKillController_Dtor,      (u32) &CKillController_DeletingDtor,
                                 (u32) &CKillController_Update,    (u32) &CKillController_SetParams,
                                 (u32) &CKillController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CController_OnMessage};
