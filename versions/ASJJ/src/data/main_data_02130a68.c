/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CDresserController_Dtor[];
extern u8 CDresserController_DeletingDtor[];
extern u8 CDresserController_GetParams[];
extern u8 CDresserController_OnMessage[];
extern u8 CDresserController_Update[];
extern u8 CDresserController_SetParams[];

u32 CDresserController_vtable[8] = {(u32) &CDresserController_Dtor,      (u32) &CDresserController_DeletingDtor,
                                    (u32) &CDresserController_Update,    (u32) &CDresserController_SetParams,
                                    (u32) &CDresserController_GetParams, (u32) &CController_OnDeactivate,
                                    (u32) &CController_OnActivate,       (u32) &CDresserController_OnMessage};
