#include "m2c.h"
extern u8 CVacuumController_OnMessage[];
extern u8 CVacuumController_GetParams[];
extern u8 CVacuumController_Dtor[];
extern u8 CVacuumController_SetParams[];
extern u8 CVacuumController_Update[];
extern u8 CVacuumController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CVacuumController_OnActivate[];
u32 CVacuumController_vtable[8] = {(u32) &CVacuumController_Dtor,       (u32) &CVacuumController_DeletingDtor,
                                   (u32) &CVacuumController_Update,     (u32) &CVacuumController_SetParams,
                                   (u32) &CVacuumController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CVacuumController_OnActivate, (u32) &CVacuumController_OnMessage};
