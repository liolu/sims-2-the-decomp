/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130020[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CFollowController_Dtor[];
extern u8 CFollowController_DeletingDtor[];
extern u8 CFollowController_GetParams[];
extern u8 CFollowController_Update[];
extern u8 CFollowController_SetParams[];

u32 data_0213002c[7] = {0x46433731, 0x6F6C6C6F, 0x6E6F4377, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130020};
u32 CFollowController_vtable[8] = {(u32) &CFollowController_Dtor,      (u32) &CFollowController_DeletingDtor,
                                   (u32) &CFollowController_Update,    (u32) &CFollowController_SetParams,
                                   (u32) &CFollowController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CController_OnMessage};
