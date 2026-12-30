#include "m2c.h"
extern u8 CBunyipController_OnMessage[];
extern u8 CBunyipController_GetParams[];
extern u8 CBunyipController_Dtor[];
extern u8 CBunyipController_SetParams[];
extern u8 CBunyipController_Update[];
extern u8 CBunyipController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CBunyipController_vtable[8] = {(u32) &CBunyipController_Dtor,      (u32) &CBunyipController_DeletingDtor,
                                   (u32) &CBunyipController_Update,    (u32) &CBunyipController_SetParams,
                                   (u32) &CBunyipController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CBunyipController_OnMessage};
