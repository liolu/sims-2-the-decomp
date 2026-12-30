/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130120[];
extern u8 CController_OnDeactivate[];
extern u8 CGoonController_Dtor[];
extern u8 CGoonController_DeletingDtor[];
extern u8 CGoonController_GetParams[];
extern u8 CGoonController_OnActivate[];
extern u8 CGoonController_OnMessage[];
extern u8 CGoonController_Update[];
extern u8 CGoonController_SetParams[];

u32 data_0213012c[7]          = {0x47433531, 0x436E6F6F, 0x72746E6F, 0x656C6C6F, 0x00000072, 0x00000000, (u32) &data_02130120};
u32 CGoonController_vtable[8] = {(u32) &CGoonController_Dtor,       (u32) &CGoonController_DeletingDtor,
                                 (u32) &CGoonController_Update,     (u32) &CGoonController_SetParams,
                                 (u32) &CGoonController_GetParams,  (u32) &CController_OnDeactivate,
                                 (u32) &CGoonController_OnActivate, (u32) &CGoonController_OnMessage};
