#include "m2c.h"
extern u8 CCrimeController_OnMessage[];
extern u8 CCrimeController_GetParams[];
extern u8 CCrimeController_Dtor[];
extern u8 CCrimeController_SetParams[];
extern u8 CCrimeController_Update[];
extern u8 CCrimeController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CCrimeController_vtable[8] = {(u32) &CCrimeController_Dtor,      (u32) &CCrimeController_DeletingDtor,
                                  (u32) &CCrimeController_Update,    (u32) &CCrimeController_SetParams,
                                  (u32) &CCrimeController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CCrimeController_OnMessage};
