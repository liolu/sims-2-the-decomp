/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CGradualLookAtController_Dtor[];
extern u8 CGradualLookAtController_DeletingDtor[];
extern u8 CGradualLookAtController_GetParams[];
extern u8 CGradualLookAtController_Update[];
extern u8 CGradualLookAtController_SetParams[];

u32 CGradualLookAtController_vtable[8] = {(u32) &CGradualLookAtController_Dtor,
                                          (u32) &CGradualLookAtController_DeletingDtor,
                                          (u32) &CGradualLookAtController_Update,
                                          (u32) &CGradualLookAtController_SetParams,
                                          (u32) &CGradualLookAtController_GetParams,
                                          (u32) &CController_OnDeactivate,
                                          (u32) &CController_OnActivate,
                                          (u32) &CController_OnMessage};
