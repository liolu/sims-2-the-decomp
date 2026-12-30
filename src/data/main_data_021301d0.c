#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CIdleController_GetParams[];
extern u8 CIdleController_Dtor[];
extern u8 CIdleController_SetParams[];
extern u8 CIdleController_Update[];
extern u8 CIdleController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CIdleController_vtable[8] = {(u32) &CIdleController_Dtor,      (u32) &CIdleController_DeletingDtor,
                                 (u32) &CIdleController_Update,    (u32) &CIdleController_SetParams,
                                 (u32) &CIdleController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CController_OnMessage};
