/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130c08[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CSinkController_Dtor[];
extern u8 CSinkController_DeletingDtor[];
extern u8 CSinkController_GetParams[];
extern u8 CSinkController_OnMessage[];
extern u8 CSinkController_Update[];
extern u8 CSinkController_SetParams[];

u32 data_02130c14[7]          = {0x53433531, 0x436B6E69, 0x72746E6F, 0x656C6C6F, 0x00000072, 0x00000000, (u32) &data_02130c08};
u32 CSinkController_vtable[8] = {(u32) &CSinkController_Dtor,      (u32) &CSinkController_DeletingDtor,
                                 (u32) &CSinkController_Update,    (u32) &CSinkController_SetParams,
                                 (u32) &CSinkController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CSinkController_OnMessage};
