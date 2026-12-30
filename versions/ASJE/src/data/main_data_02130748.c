/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213073c[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CCreateController_Dtor[];
extern u8 CCreateController_DeletingDtor[];
extern u8 CCreateController_GetParams[];
extern u8 CCreateController_Update[];
extern u8 CCreateController_SetParams[];

u32 data_02130748[7] = {0x43433731, 0x74616572, 0x6E6F4365, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_0213073c};
u32 CCreateController_vtable[8] = {(u32) &CCreateController_Dtor,      (u32) &CCreateController_DeletingDtor,
                                   (u32) &CCreateController_Update,    (u32) &CCreateController_SetParams,
                                   (u32) &CCreateController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CController_OnMessage};
