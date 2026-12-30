/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0211e160[];
extern u8 data_0211e17c[];
extern u8 data_0211e198[];
extern u8 data_0211e1d4[];
extern u8 data_0211e260[];
extern u8 data_021311d4[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CTVController_GetParams[];
extern u8 CTVController_OnMessage[];
extern u8 CTVController_Update[];
extern u8 CTVController_SetParams[];
extern u8 CTVController_DeletingDtor[];
extern u8 CTVController_Dtor[];

u32 gTvFrames[7]            = {(u32) &data_0211e160, (u32) &data_0211e17c, (u32) &data_0211e198, (u32) &data_0211e260,
                               (u32) &data_0211e1d4, 0x00000000,           (u32) &data_021311d4};
u32 CTVController_vtable[8] = {(u32) &CTVController_Dtor,      (u32) &CTVController_DeletingDtor,
                               (u32) &CTVController_Update,    (u32) &CTVController_SetParams,
                               (u32) &CTVController_GetParams, (u32) &CController_OnDeactivate,
                               (u32) &CController_OnActivate,  (u32) &CTVController_OnMessage};
