/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130168[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CCowController_Dtor[];
extern u8 CCowController_DeletingDtor[];
extern u8 CCowController_GetParams[];
extern u8 CCowController_OnMessage[];
extern u8 CCowController_Update[];
extern u8 CCowController_SetParams[];

u32 data_02130174[7]         = {0x43433431, 0x6F43776F, 0x6F72746E, 0x72656C6C, 0x00000000, 0x00000000, (u32) &data_02130168};
u32 CCowController_vtable[8] = {(u32) &CCowController_Dtor,      (u32) &CCowController_DeletingDtor,
                                (u32) &CCowController_Update,    (u32) &CCowController_SetParams,
                                (u32) &CCowController_GetParams, (u32) &CController_OnDeactivate,
                                (u32) &CController_OnActivate,   (u32) &CCowController_OnMessage};
