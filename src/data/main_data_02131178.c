#include "m2c.h"
extern u8 CShowerController_OnMessage[];
extern u8 CShowerController_GetParams[];
extern u8 CShowerController_Dtor[];
extern u8 CShowerController_SetParams[];
extern u8 CShowerController_Update[];
extern u8 CShowerController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CShowerController_vtable[8] = {(u32) &CShowerController_Dtor,      (u32) &CShowerController_DeletingDtor,
                                   (u32) &CShowerController_Update,    (u32) &CShowerController_SetParams,
                                   (u32) &CShowerController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CShowerController_OnMessage};
