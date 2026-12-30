#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CFadeController_GetParams[];
extern u8 CFadeController_Dtor[];
extern u8 CFadeController_SetParams[];
extern u8 CFadeController_Update[];
extern u8 CFadeController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CFadeController_OnActivate[];
u32 CFadeController_vtable[8] = {(u32) &CFadeController_Dtor,       (u32) &CFadeController_DeletingDtor,
                                 (u32) &CFadeController_Update,     (u32) &CFadeController_SetParams,
                                 (u32) &CFadeController_GetParams,  (u32) &CController_OnDeactivate,
                                 (u32) &CFadeController_OnActivate, (u32) &CController_OnMessage};
