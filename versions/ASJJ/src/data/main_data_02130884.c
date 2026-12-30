/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130878[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CBunyipController_Dtor[];
extern u8 CBunyipController_DeletingDtor[];
extern u8 CBunyipController_GetParams[];
extern u8 CBunyipController_OnMessage[];
extern u8 CBunyipController_Update[];
extern u8 CBunyipController_SetParams[];

u32 data_02130884[7] = {0x42433731, 0x69796E75, 0x6E6F4370, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130878};
u32 CBunyipController_vtable[8] = {(u32) &CBunyipController_Dtor,      (u32) &CBunyipController_DeletingDtor,
                                   (u32) &CBunyipController_Update,    (u32) &CBunyipController_SetParams,
                                   (u32) &CBunyipController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CBunyipController_OnMessage};
