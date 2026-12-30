#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CMoneyController_GetParams[];
extern u8 CMoneyController_Dtor[];
extern u8 CMoneyController_SetParams[];
extern u8 CMoneyController_Update[];
extern u8 CMoneyController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CMoneyController_vtable[8] = {(u32) &CMoneyController_Dtor,      (u32) &CMoneyController_DeletingDtor,
                                  (u32) &CMoneyController_Update,    (u32) &CMoneyController_SetParams,
                                  (u32) &CMoneyController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CController_OnMessage};
