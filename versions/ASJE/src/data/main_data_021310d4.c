/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CSlotMachineController_Dtor[];
extern u8 CSlotMachineController_DeletingDtor[];
extern u8 CSlotMachineController_GetParams[];
extern u8 CSlotMachineController_OnMessage[];
extern u8 CSlotMachineController_Update[];
extern u8 CSlotMachineController_SetParams[];

u32 CSlotMachineController_vtable[8] = {(u32) &CSlotMachineController_Dtor,      (u32) &CSlotMachineController_DeletingDtor,
                                        (u32) &CSlotMachineController_Update,    (u32) &CSlotMachineController_SetParams,
                                        (u32) &CSlotMachineController_GetParams, (u32) &CController_OnDeactivate,
                                        (u32) &CController_OnActivate,           (u32) &CSlotMachineController_OnMessage};
