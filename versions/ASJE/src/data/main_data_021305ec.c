/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CNotGoonCommanderController_Dtor[];
extern u8 CNotGoonCommanderController_DeletingDtor[];
extern u8 CNotGoonCommanderController_GetParams[];
extern u8 CNotGoonCommanderController_OnMessage[];
extern u8 CNotGoonCommanderController_Update[];
extern u8 CNotGoonCommanderController_SetParams[];

u32 CNotGoonCommanderController_vtable[8] = {(u32) &CNotGoonCommanderController_Dtor,
                                             (u32) &CNotGoonCommanderController_DeletingDtor,
                                             (u32) &CNotGoonCommanderController_Update,
                                             (u32) &CNotGoonCommanderController_SetParams,
                                             (u32) &CNotGoonCommanderController_GetParams,
                                             (u32) &CController_OnDeactivate,
                                             (u32) &CController_OnActivate,
                                             (u32) &CNotGoonCommanderController_OnMessage};
