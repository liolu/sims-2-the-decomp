/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131010[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CShowerController_Dtor[];
extern u8 CShowerController_DeletingDtor[];
extern u8 CShowerController_GetParams[];
extern u8 CShowerController_OnMessage[];
extern u8 CShowerController_Update[];
extern u8 CShowerController_SetParams[];

u32 data_0213101c[7] = {0x53433731, 0x65776F68, 0x6E6F4372, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02131010};
u32 CShowerController_vtable[8] = {(u32) &CShowerController_Dtor,      (u32) &CShowerController_DeletingDtor,
                                   (u32) &CShowerController_Update,    (u32) &CShowerController_SetParams,
                                   (u32) &CShowerController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CShowerController_OnMessage};
