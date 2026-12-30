/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CTreadmillController_Dtor[];
extern u8 CTreadmillController_DeletingDtor[];
extern u8 CTreadmillController_GetParams[];
extern u8 CTreadmillController_OnMessage[];
extern u8 CTreadmillController_Update[];
extern u8 CTreadmillController_SetParams[];

u32 CTreadmillController_vtable[8] = {(u32) &CTreadmillController_Dtor,      (u32) &CTreadmillController_DeletingDtor,
                                      (u32) &CTreadmillController_Update,    (u32) &CTreadmillController_SetParams,
                                      (u32) &CTreadmillController_GetParams, (u32) &CController_OnDeactivate,
                                      (u32) &CController_OnActivate,         (u32) &CTreadmillController_OnMessage};
