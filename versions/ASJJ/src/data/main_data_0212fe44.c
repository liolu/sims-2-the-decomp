/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CRandomWalkController_Dtor[];
extern u8 CRandomWalkController_DeletingDtor[];
extern u8 CRandomWalkController_GetParams[];
extern u8 CRandomWalkController_Update[];
extern u8 CRandomWalkController_OnMessage[];
extern u8 CRandomWalkController_SetParams[];

u32 CRandomWalkController_vtable[8] = {(u32) &CRandomWalkController_Dtor,      (u32) &CRandomWalkController_DeletingDtor,
                                       (u32) &CRandomWalkController_Update,    (u32) &CRandomWalkController_SetParams,
                                       (u32) &CRandomWalkController_GetParams, (u32) &CController_OnDeactivate,
                                       (u32) &CController_OnActivate,          (u32) &CRandomWalkController_OnMessage};
