/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CDestroySatDishController_Dtor[];
extern u8 CDestroySatDishController_DeletingDtor[];
extern u8 CDestroySatDishController_GetParams[];
extern u8 CDestroySatDishController_OnMessage[];
extern u8 CDestroySatDishController_Update[];
extern u8 CDestroySatDishController_SetParams[];

u32 CDestroySatDishController_vtable[8] = {(u32) &CDestroySatDishController_Dtor,
                                           (u32) &CDestroySatDishController_DeletingDtor,
                                           (u32) &CDestroySatDishController_Update,
                                           (u32) &CDestroySatDishController_SetParams,
                                           (u32) &CDestroySatDishController_GetParams,
                                           (u32) &CController_OnDeactivate,
                                           (u32) &CController_OnActivate,
                                           (u32) &CDestroySatDishController_OnMessage};
