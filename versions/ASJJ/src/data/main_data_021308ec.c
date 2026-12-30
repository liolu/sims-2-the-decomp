/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CCowthuluController_GetParams[];
extern u8 CCowthuluController_OnMessage[];
extern u8 CCowthuluController_Update[];
extern u8 CCowthuluController_SetParams[];
extern u8 CCowthuluController_DeletingDtor[];
extern u8 CCowthuluController_Dtor[];

u32 CCowthuluController_vtable[8] = {(u32) &CCowthuluController_Dtor,      (u32) &CCowthuluController_DeletingDtor,
                                     (u32) &CCowthuluController_Update,    (u32) &CCowthuluController_SetParams,
                                     (u32) &CCowthuluController_GetParams, (u32) &CController_OnDeactivate,
                                     (u32) &CController_OnActivate,        (u32) &CCowthuluController_OnMessage};
