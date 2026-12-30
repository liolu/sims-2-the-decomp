/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CAnimationController_Dtor[];
extern u8 CAnimationController_DeletingDtor[];
extern u8 CAnimationController_GetParams[];
extern u8 CAnimationController_OnActivate[];
extern u8 CAnimationController_OnDeactivate[];
extern u8 CAnimationController_Update[];
extern u8 CAnimationController_SetParams[];

u32 CAnimationController_vtable[8] = {(u32) &CAnimationController_Dtor,       (u32) &CAnimationController_DeletingDtor,
                                      (u32) &CAnimationController_Update,     (u32) &CAnimationController_SetParams,
                                      (u32) &CAnimationController_GetParams,  (u32) &CAnimationController_OnDeactivate,
                                      (u32) &CAnimationController_OnActivate, (u32) &CController_OnMessage};
