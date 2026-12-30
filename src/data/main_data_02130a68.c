#include "m2c.h"
extern u8 CScriptController_OnMessage[];
extern u8 CScriptController_GetParams[];
extern u8 CScriptController_Dtor[];
extern u8 CScriptController_SetParams[];
extern u8 CScriptController_Update[];
extern u8 CScriptController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CScriptController_OnActivate[];
u32 CScriptController_vtable[8] = {(u32) &CScriptController_Dtor,       (u32) &CScriptController_DeletingDtor,
                                   (u32) &CScriptController_Update,     (u32) &CScriptController_SetParams,
                                   (u32) &CScriptController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CScriptController_OnActivate, (u32) &CScriptController_OnMessage};
