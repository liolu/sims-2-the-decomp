/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fd38[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CLookAtController_Dtor[];
extern u8 CLookAtController_DeletingDtor[];
extern u8 CLookAtController_GetParams[];
extern u8 CLookAtController_Update[];
extern u8 CLookAtController_SetParams[];

u32 data_0212fd44[7] = {0x4C433731, 0x416B6F6F, 0x6E6F4374, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_0212fd38};
u32 CLookAtController_vtable[8] = {(u32) &CLookAtController_Dtor,      (u32) &CLookAtController_DeletingDtor,
                                   (u32) &CLookAtController_Update,    (u32) &CLookAtController_SetParams,
                                   (u32) &CLookAtController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CController_OnMessage};
