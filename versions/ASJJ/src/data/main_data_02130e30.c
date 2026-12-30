/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0211dd88[];
extern u8 data_0211dda4[];
extern u8 data_0211ddc0[];
extern u8 data_0211ddfc[];
extern u8 data_0211de88[];
extern u8 data_02130e14[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CTVController_GetParams[];
extern u8 CTVController_OnMessage[];
extern u8 CTVController_Update[];
extern u8 CTVController_SetParams[];
extern u8 CTVController_DeletingDtor[];
extern u8 CTVController_Dtor[];

u32 gTvFrames[7]            = {(u32) &data_0211dd88, (u32) &data_0211dda4, (u32) &data_0211ddc0, (u32) &data_0211de88,
                               (u32) &data_0211ddfc, 0x00000000,           (u32) &data_02130e14};
u32 CTVController_vtable[8] = {(u32) &CTVController_Dtor,      (u32) &CTVController_DeletingDtor,
                               (u32) &CTVController_Update,    (u32) &CTVController_SetParams,
                               (u32) &CTVController_GetParams, (u32) &CController_OnDeactivate,
                               (u32) &CController_OnActivate,  (u32) &CTVController_OnMessage};
