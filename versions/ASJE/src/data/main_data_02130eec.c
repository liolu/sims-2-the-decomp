/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130ee0[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CModBedController_Dtor[];
extern u8 CModBedController_DeletingDtor[];
extern u8 CModBedController_GetParams[];
extern u8 CModBedController_OnMessage[];
extern u8 CModBedController_Update[];
extern u8 CModBedController_SetParams[];

u32 data_02130eec[7] = {0x4D433731, 0x6542646F, 0x6E6F4364, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130ee0};
u32 CModBedController_vtable[8] = {(u32) &CModBedController_Dtor,      (u32) &CModBedController_DeletingDtor,
                                   (u32) &CModBedController_Update,    (u32) &CModBedController_SetParams,
                                   (u32) &CModBedController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CModBedController_OnMessage};
