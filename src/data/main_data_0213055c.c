#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CScaleController_GetParams[];
extern u8 CScaleController_Dtor[];
extern u8 CScaleController_SetParams[];
extern u8 CScaleController_Update[];
extern u8 CScaleController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CScaleController_OnActivate[];
u32 CScaleController_vtable[8] = {(u32) &CScaleController_Dtor,       (u32) &CScaleController_DeletingDtor,
                                  (u32) &CScaleController_Update,     (u32) &CScaleController_SetParams,
                                  (u32) &CScaleController_GetParams,  (u32) &CController_OnDeactivate,
                                  (u32) &CScaleController_OnActivate, (u32) &CController_OnMessage};
