/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CShopkeeperController_Dtor[];
extern u8 CShopkeeperController_DeletingDtor[];
extern u8 CShopkeeperController_GetParams[];
extern u8 CShopkeeperController_Update[];
extern u8 CShopkeeperController_SetParams[];

u32 CShopkeeperController_vtable[8] = {(u32) &CShopkeeperController_Dtor,      (u32) &CShopkeeperController_DeletingDtor,
                                       (u32) &CShopkeeperController_Update,    (u32) &CShopkeeperController_SetParams,
                                       (u32) &CShopkeeperController_GetParams, (u32) &CController_OnDeactivate,
                                       (u32) &CController_OnActivate,          (u32) &CController_OnMessage};
