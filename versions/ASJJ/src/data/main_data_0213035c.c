/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CHighFiveController_Dtor[];
extern u8 CHighFiveController_DeletingDtor[];
extern u8 CHighFiveController_GetParams[];
extern u8 CHighFiveController_OnActivate[];
extern u8 CHighFiveController_OnMessage[];
extern u8 CHighFiveController_Update[];
extern u8 CHighFiveController_SetParams[];

u32 CHighFiveController_vtable[8] = {(u32) &CHighFiveController_Dtor,       (u32) &CHighFiveController_DeletingDtor,
                                     (u32) &CHighFiveController_Update,     (u32) &CHighFiveController_SetParams,
                                     (u32) &CHighFiveController_GetParams,  (u32) &CController_OnDeactivate,
                                     (u32) &CHighFiveController_OnActivate, (u32) &CHighFiveController_OnMessage};
