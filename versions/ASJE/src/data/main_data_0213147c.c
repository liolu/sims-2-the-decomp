/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CFailureController_GetParams[];
extern u8 CFailureController_OnActivate[];
extern u8 CFailureController_OnMessage[];
extern u8 CFailureController_Update[];
extern u8 CFailureController_SetParams[];
extern u8 CFailureController_DeletingDtor[];
extern u8 CFailureController_Dtor[];

u32 CFailureController_vtable[8] = {(u32) &CFailureController_Dtor,       (u32) &CFailureController_DeletingDtor,
                                    (u32) &CFailureController_Update,     (u32) &CFailureController_SetParams,
                                    (u32) &CFailureController_GetParams,  (u32) &CController_OnDeactivate,
                                    (u32) &CFailureController_OnActivate, (u32) &CFailureController_OnMessage};
