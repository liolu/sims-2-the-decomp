/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131210[];
extern u8 CController_OnDeactivate[];
extern u8 CVacuumController_GetParams[];
extern u8 CVacuumController_OnActivate[];
extern u8 CVacuumController_OnMessage[];
extern u8 CVacuumController_Update[];
extern u8 CVacuumController_SetParams[];
extern u8 CVacuumController_DeletingDtor[];
extern u8 CVacuumController_Dtor[];

u32 data_0213121c[7] = {0x56433731, 0x75756361, 0x6E6F436D, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02131210};
u32 CVacuumController_vtable[8] = {(u32) &CVacuumController_Dtor,       (u32) &CVacuumController_DeletingDtor,
                                   (u32) &CVacuumController_Update,     (u32) &CVacuumController_SetParams,
                                   (u32) &CVacuumController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CVacuumController_OnActivate, (u32) &CVacuumController_OnMessage};
