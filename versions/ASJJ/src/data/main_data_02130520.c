/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CNPCConverseController_GetParams[];
extern u8 CNPCConverseController_OnMessage[];
extern u8 CNPCConverseController_Update[];
extern u8 CNPCConverseController_SetParams[];
extern u8 CNPCConverseController_DeletingDtor[];
extern u8 CNPCConverseController_Dtor[];

u32 CNPCConverseController_vtable[8] = {(u32) &CNPCConverseController_Dtor,      (u32) &CNPCConverseController_DeletingDtor,
                                        (u32) &CNPCConverseController_Update,    (u32) &CNPCConverseController_SetParams,
                                        (u32) &CNPCConverseController_GetParams, (u32) &CController_OnDeactivate,
                                        (u32) &CController_OnActivate,           (u32) &CNPCConverseController_OnMessage};
