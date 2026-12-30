/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130a88[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CLetterController_Dtor[];
extern u8 CLetterController_DeletingDtor[];
extern u8 CLetterController_GetParams[];
extern u8 CLetterController_OnMessage[];
extern u8 CLetterController_Update[];
extern u8 CLetterController_SetParams[];

u32 data_02130a94[7] = {0x4C433731, 0x65747465, 0x6E6F4372, 0x6C6F7274, 0x0072656C, 0x00000000, (u32) &data_02130a88};
u32 CLetterController_vtable[8] = {(u32) &CLetterController_Dtor,      (u32) &CLetterController_DeletingDtor,
                                   (u32) &CLetterController_Update,    (u32) &CLetterController_SetParams,
                                   (u32) &CLetterController_GetParams, (u32) &CController_OnDeactivate,
                                   (u32) &CController_OnActivate,      (u32) &CLetterController_OnMessage};
