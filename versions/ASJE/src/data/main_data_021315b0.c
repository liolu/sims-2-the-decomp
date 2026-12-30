/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CMetalDetectorController_GetParams[];
extern u8 CMetalDetectorController_OnActivate[];
extern u8 CMetalDetectorController_OnMessage[];
extern u8 CMetalDetectorController_Update[];
extern u8 CMetalDetectorController_SetParams[];
extern u8 CMetalDetectorController_DeletingDtor[];
extern u8 CMetalDetectorController_Dtor[];

u32 CMetalDetectorController_vtable[8] = {
    (u32) &CMetalDetectorController_Dtor,       (u32) &CMetalDetectorController_DeletingDtor,
    (u32) &CMetalDetectorController_Update,     (u32) &CMetalDetectorController_SetParams,
    (u32) &CMetalDetectorController_GetParams,  (u32) &CController_OnDeactivate,
    (u32) &CMetalDetectorController_OnActivate, (u32) &CMetalDetectorController_OnMessage};
