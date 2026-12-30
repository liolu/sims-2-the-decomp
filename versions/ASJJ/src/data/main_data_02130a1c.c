/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CDecorativeController_GetParams[];
extern u8 CDecorativeController_OnMessage[];
extern u8 CDecorativeController_Update[];
extern u8 CDecorativeController_SetParams[];
extern u8 CDecorativeController_DeletingDtor[];
extern u8 CDecorativeController_Dtor[];

u32 CDecorativeController_vtable[8] = {(u32) &CDecorativeController_Dtor,      (u32) &CDecorativeController_DeletingDtor,
                                       (u32) &CDecorativeController_Update,    (u32) &CDecorativeController_SetParams,
                                       (u32) &CDecorativeController_GetParams, (u32) &CController_OnDeactivate,
                                       (u32) &CController_OnActivate,          (u32) &CDecorativeController_OnMessage};
