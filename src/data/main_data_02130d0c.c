#include "m2c.h"
extern u8 CBlurController_OnMessage[];
extern u8 CBlurController_GetParams[];
extern u8 CBlurController_Dtor[];
extern u8 CBlurController_SetParams[];
extern u8 CBlurController_Update[];
extern u8 CBlurController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CBlurController_vtable[8] = {(u32) &CBlurController_Dtor,      (u32) &CBlurController_DeletingDtor,
                                 (u32) &CBlurController_Update,    (u32) &CBlurController_SetParams,
                                 (u32) &CBlurController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CBlurController_OnMessage};
