#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CCreateController_GetParams[];
extern u8 CCreateController_Dtor[];
extern u8 CCreateController_SetParams[];
extern u8 CCreateController_Update[];
extern u8 CCreateController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CCreateController_vtable[8] = {(u32) &CCreateController_Dtor,      (u32) &CCreateController_DeletingDtor,
                                   (u32) &CCreateController_Update,    (u32) &CCreateController_SetParams,
                                   (u32) &CCreateController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CController_OnMessage};
