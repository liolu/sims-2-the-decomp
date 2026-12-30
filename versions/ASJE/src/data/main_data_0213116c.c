/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CTumbleweedController_Dtor[];
extern u8 CTumbleweedController_DeletingDtor[];
extern u8 CTumbleweedController_GetParams[];
extern u8 CTumbleweedController_OnActivate[];
extern u8 CTumbleweedController_OnMessage[];
extern u8 CTumbleweedController_Update[];
extern u8 CTumbleweedController_SetParams[];

u32 CTumbleweedController_vtable[8] = {(u32) &CTumbleweedController_Dtor,       (u32) &CTumbleweedController_DeletingDtor,
                                       (u32) &CTumbleweedController_Update,     (u32) &CTumbleweedController_SetParams,
                                       (u32) &CTumbleweedController_GetParams,  (u32) &CController_OnDeactivate,
                                       (u32) &CTumbleweedController_OnActivate, (u32) &CTumbleweedController_OnMessage};
