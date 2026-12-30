#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CLookAtController_GetParams[];
extern u8 CLookAtController_Dtor[];
extern u8 CLookAtController_SetParams[];
extern u8 CLookAtController_Update[];
extern u8 CLookAtController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CLookAtController_vtable[8] = {(u32) &CLookAtController_Dtor,      (u32) &CLookAtController_DeletingDtor,
                                   (u32) &CLookAtController_Update,    (u32) &CLookAtController_SetParams,
                                   (u32) &CLookAtController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CController_OnMessage};
