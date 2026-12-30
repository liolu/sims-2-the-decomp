/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CAttachedObjAnimController_Dtor[];
extern u8 CAttachedObjAnimController_DeletingDtor[];
extern u8 CAttachedObjAnimController_GetParams[];
extern u8 CAttachedObjAnimController_Update[];
extern u8 CAttachedObjAnimController_SetParams[];

u32 CAttachedObjAnimController_vtable[8] = {(u32) &CAttachedObjAnimController_Dtor,
                                            (u32) &CAttachedObjAnimController_DeletingDtor,
                                            (u32) &CAttachedObjAnimController_Update,
                                            (u32) &CAttachedObjAnimController_SetParams,
                                            (u32) &CAttachedObjAnimController_GetParams,
                                            (u32) &CController_OnDeactivate,
                                            (u32) &CController_OnActivate,
                                            (u32) &CController_OnMessage};
