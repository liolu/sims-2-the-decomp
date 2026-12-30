#include "m2c.h"
extern u8 CSocialController_OnMessage[];
extern u8 CSocialController_GetParams[];
extern u8 CSocialController_Dtor[];
extern u8 CSocialController_SetParams[];
extern u8 CSocialController_Update[];
extern u8 CSocialController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CSocialController_vtable[8] = {(u32) &CSocialController_Dtor,      (u32) &CSocialController_DeletingDtor,
                                   (u32) &CSocialController_Update,    (u32) &CSocialController_SetParams,
                                   (u32) &CSocialController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CSocialController_OnMessage};
