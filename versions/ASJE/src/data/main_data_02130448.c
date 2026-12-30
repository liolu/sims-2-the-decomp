/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0213043c[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CNPCController_GetParams[];
extern u8 CNPCController_OnMessage[];
extern u8 CNPCController_Update[];
extern u8 CNPCController_SetParams[];
extern u8 CNPCController_DeletingDtor[];
extern u8 CNPCController_Dtor[];

u32 data_02130448[7]         = {0x4E433431, 0x6F434350, 0x6F72746E, 0x72656C6C, 0x00000000, 0x00000000, (u32) &data_0213043c};
u32 CNPCController_vtable[8] = {(u32) &CNPCController_Dtor,      (u32) &CNPCController_DeletingDtor,
                                (u32) &CNPCController_Update,    (u32) &CNPCController_SetParams,
                                (u32) &CNPCController_GetParams, (u32) &CController_OnDeactivate,
                                (u32) &CController_OnActivate,   (u32) &CNPCController_OnMessage};
