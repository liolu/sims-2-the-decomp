/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CWatergunController_GetParams[];
extern u8 CWatergunController_OnActivate[];
extern u8 CWatergunController_OnMessage[];
extern u8 CWatergunController_Update[];
extern u8 CWatergunController_SetParams[];
extern u8 CWatergunController_DeletingDtor[];
extern u8 CWatergunController_Dtor[];

u32 CWatergunController_vtable[8] = {(u32) &CWatergunController_Dtor,       (u32) &CWatergunController_DeletingDtor,
                                     (u32) &CWatergunController_Update,     (u32) &CWatergunController_SetParams,
                                     (u32) &CWatergunController_GetParams,  (u32) &CController_OnDeactivate,
                                     (u32) &CWatergunController_OnActivate, (u32) &CWatergunController_OnMessage};
