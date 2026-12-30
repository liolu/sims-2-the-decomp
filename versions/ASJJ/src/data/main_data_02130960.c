/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130954[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CFridgeController_Dtor[];
extern u8 CFridgeController_DeletingDtor[];
extern u8 CFridgeController_GetParams[];
extern u8 CFridgeController_OnMessage[];
extern u8 CFridgeController_Update[];
extern u8 CFridgeController_SetParams[];

u32 data_02130960[7] = {0x46433731, 0x67646972, 0x6E6F4365, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130954};
u32 CFridgeController_vtable[8] = {(u32) &CFridgeController_Dtor,      (u32) &CFridgeController_DeletingDtor,
                                   (u32) &CFridgeController_Update,    (u32) &CFridgeController_SetParams,
                                   (u32) &CFridgeController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CFridgeController_OnMessage};
