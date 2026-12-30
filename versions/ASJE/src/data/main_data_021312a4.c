/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CYetiStatueController_Dtor[];
extern u8 CYetiStatueController_DeletingDtor[];
extern u8 CYetiStatueController_GetParams[];
extern u8 CYetiStatueController_Update[];
extern u8 CYetiStatueController_SetParams[];

u32 CYetiStatueController_vtable[8] = {(u32) &CYetiStatueController_Dtor,      (u32) &CYetiStatueController_DeletingDtor,
                                       (u32) &CYetiStatueController_Update,    (u32) &CYetiStatueController_SetParams,
                                       (u32) &CYetiStatueController_GetParams, (u32) &CController_OnDeactivate,
                                       (u32) &CController_OnActivate,          (u32) &CController_OnMessage};
