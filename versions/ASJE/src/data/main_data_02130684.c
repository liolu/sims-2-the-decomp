/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CWaitForController_Dtor[];
extern u8 CWaitForController_DeletingDtor[];
extern u8 CWaitForController_GetParams[];
extern u8 CWaitForController_OnMessage[];
extern u8 CWaitForController_Update[];
extern u8 CWaitForController_SetParams[];

u32 CWaitForController_vtable[8] = {(u32) &CWaitForController_Dtor,      (u32) &CWaitForController_DeletingDtor,
                                    (u32) &CWaitForController_Update,    (u32) &CWaitForController_SetParams,
                                    (u32) &CWaitForController_GetParams, (u32) &CController_OnDeactivate,
                                    (u32) &CController_OnActivate,       (u32) &CWaitForController_OnMessage};
