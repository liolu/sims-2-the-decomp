/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CRunScriptController_Dtor[];
extern u8 CRunScriptController_DeletingDtor[];
extern u8 CRunScriptController_GetParams[];
extern u8 CRunScriptController_OnMessage[];
extern u8 CRunScriptController_Update[];
extern u8 CRunScriptController_SetParams[];

u32 CRunScriptController_vtable[8] = {(u32) &CRunScriptController_Dtor,      (u32) &CRunScriptController_DeletingDtor,
                                      (u32) &CRunScriptController_Update,    (u32) &CRunScriptController_SetParams,
                                      (u32) &CRunScriptController_GetParams, (u32) &CController_OnDeactivate,
                                      (u32) &CController_OnActivate,         (u32) &CRunScriptController_OnMessage};
