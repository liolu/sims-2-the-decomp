/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CAttachObjectController_Dtor[];
extern u8 CAttachObjectController_DeletingDtor[];
extern u8 CAttachObjectController_GetParams[];
extern u8 CAttachObjectController_Update[];
extern u8 CAttachObjectController_SetParams[];

u32 CAttachObjectController_vtable[8] = {(u32) &CAttachObjectController_Dtor,
                                         (u32) &CAttachObjectController_DeletingDtor,
                                         (u32) &CAttachObjectController_Update,
                                         (u32) &CAttachObjectController_SetParams,
                                         (u32) &CAttachObjectController_GetParams,
                                         (u32) &CController_OnDeactivate,
                                         (u32) &CController_OnActivate,
                                         (u32) &CController_OnMessage};
