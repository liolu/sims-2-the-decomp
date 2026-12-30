/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130784[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CSocialController_Dtor[];
extern u8 CSocialController_DeletingDtor[];
extern u8 CSocialController_GetParams[];
extern u8 CSocialController_OnMessage[];
extern u8 CSocialController_Update[];
extern u8 CSocialController_SetParams[];

u32 data_02130790[7] = {0x53433731, 0x6169636F, 0x6E6F436C, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130784};
u32 CSocialController_vtable[8] = {(u32) &CSocialController_Dtor,      (u32) &CSocialController_DeletingDtor,
                                   (u32) &CSocialController_Update,    (u32) &CSocialController_SetParams,
                                   (u32) &CSocialController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CSocialController_OnMessage};
