/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CUseObjectController_Dtor[];
extern u8 CUseObjectController_DeletingDtor[];
extern u8 CUseObjectController_GetParams[];
extern u8 CUseObjectController_OnActivate[];
extern u8 CUseObjectController_OnMessage[];
extern u8 CUseObjectController_Update[];
extern u8 CUseObjectController_SetParams[];

u32 CUseObjectController_vtable[8] = {(u32) &CUseObjectController_Dtor,       (u32) &CUseObjectController_DeletingDtor,
                                      (u32) &CUseObjectController_Update,     (u32) &CUseObjectController_SetParams,
                                      (u32) &CUseObjectController_GetParams,  (u32) &CController_OnDeactivate,
                                      (u32) &CUseObjectController_OnActivate, (u32) &CUseObjectController_OnMessage};
