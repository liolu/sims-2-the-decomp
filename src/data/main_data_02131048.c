#include "m2c.h"
extern u8 CModBedController_OnMessage[];
extern u8 CModBedController_GetParams[];
extern u8 CModBedController_Dtor[];
extern u8 CModBedController_SetParams[];
extern u8 CModBedController_Update[];
extern u8 CModBedController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CModBedController_vtable[8] = {(u32) &CModBedController_Dtor,      (u32) &CModBedController_DeletingDtor,
                                   (u32) &CModBedController_Update,    (u32) &CModBedController_SetParams,
                                   (u32) &CModBedController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CModBedController_OnMessage};
