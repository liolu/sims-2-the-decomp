#include "m2c.h"
extern u8 CTVController_OnMessage[];
extern u8 CTVController_GetParams[];
extern u8 CTVController_Dtor[];
extern u8 CTVController_SetParams[];
extern u8 CTVController_Update[];
extern u8 CTVController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CTVController_vtable[8] = {(u32) &CTVController_Dtor,      (u32) &CTVController_DeletingDtor,
                               (u32) &CTVController_Update,    (u32) &CTVController_SetParams,
                               (u32) &CTVController_GetParams, (u32) &CController_OnDeactivate,
                               (u32) &CController_OnActivate,  (u32) &CTVController_OnMessage};
