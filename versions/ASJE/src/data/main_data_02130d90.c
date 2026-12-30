/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CPocketableObjectController_GetParams[];
extern u8 CPocketableObjectController_OnMessage[];
extern u8 CPocketableObjectController_Update[];
extern u8 CPocketableObjectController_SetParams[];
extern u8 CPocketableObjectController_DeletingDtor[];
extern u8 CPocketableObjectController_Dtor[];

u32 CPocketableObjectController_vtable[8] = {(u32) &CPocketableObjectController_Dtor,
                                             (u32) &CPocketableObjectController_DeletingDtor,
                                             (u32) &CPocketableObjectController_Update,
                                             (u32) &CPocketableObjectController_SetParams,
                                             (u32) &CPocketableObjectController_GetParams,
                                             (u32) &CController_OnDeactivate,
                                             (u32) &CController_OnActivate,
                                             (u32) &CPocketableObjectController_OnMessage};
