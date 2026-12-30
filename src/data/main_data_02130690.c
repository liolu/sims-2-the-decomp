#include "m2c.h"
extern u8 CCowController_OnMessage[];
extern u8 CCowController_GetParams[];
extern u8 CCowController_Dtor[];
extern u8 CCowController_SetParams[];
extern u8 CCowController_Update[];
extern u8 CCowController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CCowController_vtable[8] = {(u32) &CCowController_Dtor,      (u32) &CCowController_DeletingDtor,
                                (u32) &CCowController_Update,    (u32) &CCowController_SetParams,
                                (u32) &CCowController_GetParams, (u32) &CController_OnDeactivate,
                                (u32) &CController_OnActivate,   (u32) &CCowController_OnMessage};
