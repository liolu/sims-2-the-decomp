#include "m2c.h"
extern u8 CFridgeController_OnMessage[];
extern u8 CFridgeController_GetParams[];
extern u8 CFridgeController_Dtor[];
extern u8 CFridgeController_SetParams[];
extern u8 CFridgeController_Update[];
extern u8 CFridgeController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CFridgeController_vtable[8] = {(u32) &CFridgeController_Dtor,      (u32) &CFridgeController_DeletingDtor,
                                   (u32) &CFridgeController_Update,    (u32) &CFridgeController_SetParams,
                                   (u32) &CFridgeController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CFridgeController_OnMessage};
