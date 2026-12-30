/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CWaypointController_GetParams[];
extern u8 CWaypointController_Update[];
extern u8 CWaypointController_SetParams[];
extern u8 CWaypointController_DeletingDtor[];
extern u8 CWaypointController_Dtor[];

u32 CWaypointController_vtable[8] = {(u32) &CWaypointController_Dtor,      (u32) &CWaypointController_DeletingDtor,
                                     (u32) &CWaypointController_Update,    (u32) &CWaypointController_SetParams,
                                     (u32) &CWaypointController_GetParams, (u32) &CController_OnDeactivate,
                                     (u32) &CController_OnActivate,        (u32) &CController_OnMessage};
