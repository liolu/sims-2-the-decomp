#include "m2c.h"
extern u8 CController_OnMessage[];
extern u8 CMoveToController_GetParams[];
extern u8 CMoveToController_Dtor[];
extern u8 CMoveToController_SetParams[];
extern u8 CMoveToController_Update[];
extern u8 CMoveToController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CMoveToController_OnActivate[];
u32 CMoveToController_vtable[8] = {(u32) &CMoveToController_Dtor,       (u32) &CMoveToController_DeletingDtor,
                                   (u32) &CMoveToController_Update,     (u32) &CMoveToController_SetParams,
                                   (u32) &CMoveToController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CMoveToController_OnActivate, (u32) &CController_OnMessage};
