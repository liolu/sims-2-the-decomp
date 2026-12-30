/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CGuisseppiController_Dtor[];
extern u8 CGuisseppiController_DeletingDtor[];
extern u8 CGuisseppiController_GetParams[];
extern u8 CGuisseppiController_OnMessage[];
extern u8 CGuisseppiController_Update[];
extern u8 CGuisseppiController_SetParams[];

u32 CGuisseppiController_vtable[8] = {(u32) &CGuisseppiController_Dtor,      (u32) &CGuisseppiController_DeletingDtor,
                                      (u32) &CGuisseppiController_Update,    (u32) &CGuisseppiController_SetParams,
                                      (u32) &CGuisseppiController_GetParams, (u32) &CController_OnDeactivate,
                                      (u32) &CController_OnActivate,         (u32) &CGuisseppiController_OnMessage};
