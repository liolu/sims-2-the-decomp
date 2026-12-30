#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CFollowController_GetParams[];
extern u8 CFollowController_Dtor[];
extern u8 CFollowController_SetParams[];
extern u8 CFollowController_Update[];
extern u8 CFollowController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CFollowController_vtable[8] = {(u32) &CFollowController_Dtor,      (u32) &CFollowController_DeletingDtor,
                                   (u32) &CFollowController_Update,    (u32) &CFollowController_SetParams,
                                   (u32) &CFollowController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CController_OnMessage};
