#include "m2c.h"
extern u8 CLetterController_OnMessage[];
extern u8 CLetterController_GetParams[];
extern u8 CLetterController_Dtor[];
extern u8 CLetterController_SetParams[];
extern u8 CLetterController_Update[];
extern u8 CLetterController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CLetterController_vtable[8] = {(u32) &CLetterController_Dtor,      (u32) &CLetterController_DeletingDtor,
                                   (u32) &CLetterController_Update,    (u32) &CLetterController_SetParams,
                                   (u32) &CLetterController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CLetterController_OnMessage};
