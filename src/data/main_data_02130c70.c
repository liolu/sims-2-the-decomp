#include "m2c.h"
extern u8 CArcadeController_OnMessage[];
extern u8 CArcadeController_GetParams[];
extern u8 CArcadeController_Dtor[];
extern u8 CArcadeController_SetParams[];
extern u8 CArcadeController_Update[];
extern u8 CArcadeController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CArcadeController_OnActivate[];
u32 CArcadeController_vtable[8] = {(u32) &CArcadeController_Dtor,       (u32) &CArcadeController_DeletingDtor,
                                   (u32) &CArcadeController_Update,     (u32) &CArcadeController_SetParams,
                                   (u32) &CArcadeController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CArcadeController_OnActivate, (u32) &CArcadeController_OnMessage};
