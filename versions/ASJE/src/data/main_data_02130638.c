/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CRebootAIController_Dtor[];
extern u8 CRebootAIController_DeletingDtor[];
extern u8 CRebootAIController_GetParams[];
extern u8 CRebootAIController_Update[];
extern u8 CRebootAIController_SetParams[];

u32 CRebootAIController_vtable[8] = {(u32) &CRebootAIController_Dtor,      (u32) &CRebootAIController_DeletingDtor,
                                     (u32) &CRebootAIController_Update,    (u32) &CRebootAIController_SetParams,
                                     (u32) &CRebootAIController_GetParams, (u32) &CController_OnDeactivate,
                                     (u32) &CController_OnActivate,        (u32) &CController_OnMessage};
