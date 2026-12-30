/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fdd0[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CMoveToController_Dtor[];
extern u8 CMoveToController_DeletingDtor[];
extern u8 CMoveToController_GetParams[];
extern u8 CMoveToController_OnActivate[];
extern u8 CMoveToController_Update[];
extern u8 CMoveToController_SetParams[];

u32 data_0212fddc[7] = {0x4D433731, 0x5465766F, 0x6E6F436F, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_0212fdd0};
u32 CMoveToController_vtable[8] = {(u32) &CMoveToController_Dtor,       (u32) &CMoveToController_DeletingDtor,
                                   (u32) &CMoveToController_Update,     (u32) &CMoveToController_SetParams,
                                   (u32) &CMoveToController_GetParams,  (u32) &CController_OnDeactivate,
                                   (u32) &CMoveToController_OnActivate, (u32) &CController_OnMessage};
