/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CCoreStateController_Dtor[];
extern u8 CCoreStateController_DeletingDtor[];
extern u8 CCoreStateController_GetParams[];
extern u8 CCoreStateController_Update[];
extern u8 CCoreStateController_SetParams[];

u32 CCoreStateController_vtable[8] = {(u32) &CCoreStateController_Dtor,      (u32) &CCoreStateController_DeletingDtor,
                                      (u32) &CCoreStateController_Update,    (u32) &CCoreStateController_SetParams,
                                      (u32) &CCoreStateController_GetParams, (u32) &CController_OnDeactivate,
                                      (u32) &CController_OnActivate,         (u32) &CController_OnMessage};
