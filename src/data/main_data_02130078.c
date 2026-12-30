/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130070[];
extern u8 ControllerParams_GetCallback[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CController_DeletingDtor[];
extern u8 CController_Dtor[];

u32 data_02130078[6]      = {0x43433131, 0x72746E6F, 0x656C6C6F, 0x00000072, 0x00000000, (u32) &data_02130070};
u32 CController_vtable[8] = {(u32) &CController_Dtor,
                             (u32) &CController_DeletingDtor,
                             0x00000000,
                             0x00000000,
                             (u32) &ControllerParams_GetCallback,
                             (u32) &CController_OnDeactivate,
                             (u32) &CController_OnActivate,
                             (u32) &CController_OnMessage};
