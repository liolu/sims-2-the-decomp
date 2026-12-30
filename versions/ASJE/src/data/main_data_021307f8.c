/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CMenuSwitchController_Dtor[];
extern u8 CMenuSwitchController_DeletingDtor[];
extern u8 CMenuSwitchController_GetParams[];
extern u8 CMenuSwitchController_Update[];
extern u8 CMenuSwitchController_SetParams[];

u32 CMenuSwitchController_vtable[8] = {(u32) &CMenuSwitchController_Dtor,      (u32) &CMenuSwitchController_DeletingDtor,
                                       (u32) &CMenuSwitchController_Update,    (u32) &CMenuSwitchController_SetParams,
                                       (u32) &CMenuSwitchController_GetParams, (u32) &CController_OnDeactivate,
                                       (u32) &CController_OnActivate,          (u32) &CController_OnMessage};
