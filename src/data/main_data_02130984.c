#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CMessageController_GetParams[];
extern u8 CMessageController_Dtor[];
extern u8 CMessageController_SetParams[];
extern u8 CMessageController_Update[];
extern u8 CMessageController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CMessageController_vtable[8] = {(u32) &CMessageController_Dtor,      (u32) &CMessageController_DeletingDtor,
                                    (u32) &CMessageController_Update,    (u32) &CMessageController_SetParams,
                                    (u32) &CMessageController_GetParams, (u32) &CController_OnDeactivate,
                                    (u32) &CController_OnActivate,       (u32) &CController_OnMessage};
