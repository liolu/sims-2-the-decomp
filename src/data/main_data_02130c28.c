#include "m2c.h"
extern u8 CChairController_OnMessage[];
extern u8 CChairController_GetParams[];
extern u8 CChairController_Dtor[];
extern u8 CChairController_SetParams[];
extern u8 CChairController_Update[];
extern u8 CChairController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CChairController_vtable[8] = {(u32) &CChairController_Dtor,      (u32) &CChairController_DeletingDtor,
                                  (u32) &CChairController_Update,    (u32) &CChairController_SetParams,
                                  (u32) &CChairController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CChairController_OnMessage};
