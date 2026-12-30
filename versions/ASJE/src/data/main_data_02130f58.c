/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CMoneyMachineController_Dtor[];
extern u8 CMoneyMachineController_DeletingDtor[];
extern u8 CMoneyMachineController_GetParams[];
extern u8 CMoneyMachineController_OnMessage[];
extern u8 CMoneyMachineController_Update[];
extern u8 CMoneyMachineController_SetParams[];

u32 CMoneyMachineController_vtable[8] = {(u32) &CMoneyMachineController_Dtor,
                                         (u32) &CMoneyMachineController_DeletingDtor,
                                         (u32) &CMoneyMachineController_Update,
                                         (u32) &CMoneyMachineController_SetParams,
                                         (u32) &CMoneyMachineController_GetParams,
                                         (u32) &CController_OnDeactivate,
                                         (u32) &CController_OnActivate,
                                         (u32) &CMoneyMachineController_OnMessage};
