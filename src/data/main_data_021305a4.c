#include "m2c.h"
extern u8 CNPCController_OnMessage[];
extern u8 CNPCController_GetParams[];
extern u8 CNPCController_Dtor[];
extern u8 CNPCController_SetParams[];
extern u8 CNPCController_Update[];
extern u8 CNPCController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CNPCController_vtable[8] = {(u32) &CNPCController_Dtor,      (u32) &CNPCController_DeletingDtor,
                                (u32) &CNPCController_Update,    (u32) &CNPCController_SetParams,
                                (u32) &CNPCController_GetParams, (u32) &CController_OnDeactivate,
                                (u32) &CController_OnActivate,   (u32) &CNPCController_OnMessage};
