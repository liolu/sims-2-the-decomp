#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CSFXController_GetParams[];
extern u8 CSFXController_Dtor[];
extern u8 CSFXController_SetParams[];
extern u8 CSFXController_Update[];
extern u8 CSFXController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CSFXController_vtable[8] = {(u32) &CSFXController_Dtor,      (u32) &CSFXController_DeletingDtor,
                                (u32) &CSFXController_Update,    (u32) &CSFXController_SetParams,
                                (u32) &CSFXController_GetParams, (u32) &CController_OnDeactivate,
                                (u32) &CController_OnActivate,   (u32) &CController_OnMessage};
