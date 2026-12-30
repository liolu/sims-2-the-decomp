/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CController_OnDeactivate[];
extern u8 CClothingController_GetParams[];
extern u8 CClothingController_OnActivate[];
extern u8 CClothingController_OnMessage[];
extern u8 CClothingController_Update[];
extern u8 CClothingController_SetParams[];
extern u8 CClothingController_DeletingDtor[];
extern u8 CClothingController_Dtor[];

u32 CClothingController_vtable[8] = {(u32) &CClothingController_Dtor,       (u32) &CClothingController_DeletingDtor,
                                     (u32) &CClothingController_Update,     (u32) &CClothingController_SetParams,
                                     (u32) &CClothingController_GetParams,  (u32) &CController_OnDeactivate,
                                     (u32) &CClothingController_OnActivate, (u32) &CClothingController_OnMessage};
