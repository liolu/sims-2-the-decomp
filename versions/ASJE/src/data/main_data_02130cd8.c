/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130ccc[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CFlameController_Dtor[];
extern u8 CFlameController_DeletingDtor[];
extern u8 CFlameController_GetParams[];
extern u8 CFlameController_OnActivate[];
extern u8 CFlameController_Update[];
extern u8 CFlameController_SetParams[];

u32 data_02130cd8[7] = {0x46433631, 0x656D616C, 0x746E6F43, 0x6C6C6F72, 0x00007265, 0x00000000, (u32) &data_02130ccc};
u32 CFlameController_vtable[8] = {(u32) &CFlameController_Dtor,       (u32) &CFlameController_DeletingDtor,
                                  (u32) &CFlameController_Update,     (u32) &CFlameController_SetParams,
                                  (u32) &CFlameController_GetParams,  (u32) &CController_OnDeactivate,
                                  (u32) &CFlameController_OnActivate, (u32) &CController_OnMessage};
