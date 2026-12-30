/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CUseFridgeController_Dtor[];
extern u8 CUseFridgeController_DeletingDtor[];
extern u8 CUseFridgeController_GetParams[];
extern u8 CUseFridgeController_OnActivate[];
extern u8 CUseFridgeController_OnMessage[];
extern u8 CUseFridgeController_Update[];
extern u8 CUseFridgeController_SetParams[];

u32 CUseFridgeController_vtable[8] = {(u32) &CUseFridgeController_Dtor,       (u32) &CUseFridgeController_DeletingDtor,
                                      (u32) &CUseFridgeController_Update,     (u32) &CUseFridgeController_SetParams,
                                      (u32) &CUseFridgeController_GetParams,  (u32) &CController_OnDeactivate,
                                      (u32) &CUseFridgeController_OnActivate, (u32) &CUseFridgeController_OnMessage};
