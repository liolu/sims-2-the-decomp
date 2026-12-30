/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CZoltronController_Dtor[];
extern u8 CZoltronController_DeletingDtor[];
extern u8 CZoltronController_GetParams[];
extern u8 CZoltronController_OnMessage[];
extern u8 CZoltronController_Update[];
extern u8 CZoltronController_SetParams[];

u32 CZoltronController_vtable[8] = {(u32) &CZoltronController_Dtor,      (u32) &CZoltronController_DeletingDtor,
                                    (u32) &CZoltronController_Update,    (u32) &CZoltronController_SetParams,
                                    (u32) &CZoltronController_GetParams, (u32) &CController_OnDeactivate,
                                    (u32) &CController_OnActivate,       (u32) &CZoltronController_OnMessage};
