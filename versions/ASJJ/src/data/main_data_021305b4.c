/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CSetDirtyController_Dtor[];
extern u8 CSetDirtyController_DeletingDtor[];
extern u8 CSetDirtyController_GetParams[];
extern u8 CSetDirtyController_Update[];
extern u8 CSetDirtyController_SetParams[];

u32 CSetDirtyController_vtable[8] = {(u32) &CSetDirtyController_Dtor,      (u32) &CSetDirtyController_DeletingDtor,
                                     (u32) &CSetDirtyController_Update,    (u32) &CSetDirtyController_SetParams,
                                     (u32) &CSetDirtyController_GetParams, (u32) &CController_OnDeactivate,
                                     (u32) &CController_OnActivate,        (u32) &CController_OnMessage};
