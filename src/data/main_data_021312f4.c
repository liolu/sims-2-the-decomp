#include "m2c.h"
extern u8 CTrashController_OnMessage[];
extern u8 CTrashController_GetParams[];
extern u8 CTrashController_Dtor[];
extern u8 CTrashController_SetParams[];
extern u8 CTrashController_Update[];
extern u8 CTrashController_DeletingDtor[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
u32 CTrashController_vtable[8] = {(u32) &CTrashController_Dtor,      (u32) &CTrashController_DeletingDtor,
                                  (u32) &CTrashController_Update,    (u32) &CTrashController_SetParams,
                                  (u32) &CTrashController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CTrashController_OnMessage};
