/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021307e4[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CBlurController_Dtor[];
extern u8 CBlurController_DeletingDtor[];
extern u8 CBlurController_GetParams[];
extern u8 CBlurController_OnMessage[];
extern u8 CBlurController_Update[];
extern u8 CBlurController_SetParams[];

u32 data_021307f0[7]          = {0x42433531, 0x4372756C, 0x72746E6F, 0x656C6C6F, 0x00000072, 0x00000000, (u32) &data_021307e4};
u32 CBlurController_vtable[8] = {(u32) &CBlurController_Dtor,      (u32) &CBlurController_DeletingDtor,
                                 (u32) &CBlurController_Update,    (u32) &CBlurController_SetParams,
                                 (u32) &CBlurController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CBlurController_OnMessage};
