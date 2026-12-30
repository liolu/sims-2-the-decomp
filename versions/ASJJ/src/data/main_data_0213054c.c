/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130540[];
extern u8 CController_OnDeactivate[];
extern u8 CScriptController_Dtor[];
extern u8 CScriptController_DeletingDtor[];
extern u8 CScriptController_GetParams[];
extern u8 CScriptController_OnActivate[];
extern u8 CScriptController_OnMessage[];
extern u8 CScriptController_Update[];
extern u8 CScriptController_SetParams[];

u32 data_0213054c[7] = {0x53433731, 0x70697263, 0x6E6F4374, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130540};
u32 CScriptController_vtable[8] = {(u32) &CScriptController_Dtor,       (u32) &CScriptController_DeletingDtor,
                                   (u32) &CScriptController_Update,     (u32) &CScriptController_SetParams,
                                   (u32) &CScriptController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CScriptController_OnActivate, (u32) &CScriptController_OnMessage};
