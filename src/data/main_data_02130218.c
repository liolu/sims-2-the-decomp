#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CKillController_GetParams[];
extern u8 CKillController_Dtor[];
extern u8 CKillController_SetParams[];
extern u8 CKillController_Update[];
extern u8 CKillController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CKillController_vtable[8] = {(u32) &CKillController_Dtor,      (u32) &CKillController_DeletingDtor,
                                 (u32) &CKillController_Update,    (u32) &CKillController_SetParams,
                                 (u32) &CKillController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CController_OnMessage};
