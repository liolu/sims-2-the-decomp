/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CBubblerController_Dtor[];
extern u8 CBubblerController_DeletingDtor[];
extern u8 CBubblerController_GetParams[];
extern u8 CBubblerController_OnMessage[];
extern u8 CBubblerController_Update[];
extern u8 CBubblerController_SetParams[];

u32 CBubblerController_vtable[8] = {(u32) &CBubblerController_Dtor,      (u32) &CBubblerController_DeletingDtor,
                                    (u32) &CBubblerController_Update,    (u32) &CBubblerController_SetParams,
                                    (u32) &CBubblerController_GetParams, (u32) &CController_OnDeactivate,
                                    (u32) &CController_OnActivate,       (u32) &CBubblerController_OnMessage};
