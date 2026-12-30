#include "m2c.h"
extern u8 CGhostController_OnMessage[];
extern u8 CGhostController_GetParams[];
extern u8 CGhostController_Dtor[];
extern u8 CGhostController_SetParams[];
extern u8 CGhostController_Update[];
extern u8 CGhostController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CGhostController_vtable[8] = {(u32) &CGhostController_Dtor,      (u32) &CGhostController_DeletingDtor,
                                  (u32) &CGhostController_Update,    (u32) &CGhostController_SetParams,
                                  (u32) &CGhostController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CGhostController_OnMessage};
