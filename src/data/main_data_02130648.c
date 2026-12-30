#include "m2c.h"
extern u8 CGoonController_OnMessage[];
extern u8 CGoonController_GetParams[];
extern u8 CGoonController_Dtor[];
extern u8 CGoonController_SetParams[];
extern u8 CGoonController_Update[];
extern u8 CGoonController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CGoonController_OnActivate[];
u32 CGoonController_vtable[8] = {(u32) &CGoonController_Dtor,       (u32) &CGoonController_DeletingDtor,
                                 (u32) &CGoonController_Update,     (u32) &CGoonController_SetParams,
                                 (u32) &CGoonController_GetParams,  (u32) &CController_OnDeactivate,
                                 (u32) &CGoonController_OnActivate, (u32) &CGoonController_OnMessage};
