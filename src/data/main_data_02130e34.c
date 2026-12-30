#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CFlameController_GetParams[];
extern u8 CFlameController_Dtor[];
extern u8 CFlameController_SetParams[];
extern u8 CFlameController_Update[];
extern u8 CFlameController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CFlameController_OnActivate[];
u32 CFlameController_vtable[8] = {(u32) &CFlameController_Dtor,       (u32) &CFlameController_DeletingDtor,
                                  (u32) &CFlameController_Update,     (u32) &CFlameController_SetParams,
                                  (u32) &CFlameController_GetParams,  (u32) &CController_OnDeactivate,
                                  (u32) &CFlameController_OnActivate, (u32) &CController_OnMessage};
