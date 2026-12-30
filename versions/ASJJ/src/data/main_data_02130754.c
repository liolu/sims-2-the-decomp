/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130748[];
extern u8 CController_OnDeactivate[];
extern u8 CArcadeController_GetParams[];
extern u8 CArcadeController_OnActivate[];
extern u8 CArcadeController_OnMessage[];
extern u8 CArcadeController_Update[];
extern u8 CArcadeController_SetParams[];
extern u8 CArcadeController_DeletingDtor[];
extern u8 CArcadeController_Dtor[];

u32 data_02130754[7] = {0x41433731, 0x64616372, 0x6E6F4365, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130748};
u32 CArcadeController_vtable[8] = {(u32) &CArcadeController_Dtor,       (u32) &CArcadeController_DeletingDtor,
                                   (u32) &CArcadeController_Update,     (u32) &CArcadeController_SetParams,
                                   (u32) &CArcadeController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CArcadeController_OnActivate, (u32) &CArcadeController_OnMessage};
