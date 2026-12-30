/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CActorFlagController_Dtor[];
extern u8 CActorFlagController_DeletingDtor[];
extern u8 CActorFlagController_GetParams[];
extern u8 CActorFlagController_Update[];
extern u8 CActorFlagController_SetParams[];

u32 CActorFlagController_vtable[8] = {(u32) &CActorFlagController_Dtor,      (u32) &CActorFlagController_DeletingDtor,
                                      (u32) &CActorFlagController_Update,    (u32) &CActorFlagController_SetParams,
                                      (u32) &CActorFlagController_GetParams, (u32) &CController_OnDeactivate,
                                      (u32) &CController_OnActivate,         (u32) &CController_OnMessage};
