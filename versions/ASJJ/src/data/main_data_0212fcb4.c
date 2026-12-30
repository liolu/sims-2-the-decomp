/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fca8[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CIdleController_Dtor[];
extern u8 CIdleController_DeletingDtor[];
extern u8 CIdleController_GetParams[];
extern u8 CIdleController_Update[];
extern u8 CIdleController_SetParams[];

u32 data_0212fcb4[7]          = {0x49433531, 0x43656C64, 0x72746E6F, 0x656C6C6F, 0x00000072, 0x00000000, (u32) &data_0212fca8};
u32 CIdleController_vtable[8] = {(u32) &CIdleController_Dtor,      (u32) &CIdleController_DeletingDtor,
                                 (u32) &CIdleController_Update,    (u32) &CIdleController_SetParams,
                                 (u32) &CIdleController_GetParams, (u32) &CController_OnDeactivate,
                                 (u32) &CController_OnActivate,    (u32) &CController_OnMessage};
