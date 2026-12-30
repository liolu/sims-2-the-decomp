/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021313b8[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CCrimeController_GetParams[];
extern u8 CCrimeController_OnMessage[];
extern u8 CCrimeController_Update[];
extern u8 CCrimeController_SetParams[];
extern u8 CCrimeController_DeletingDtor[];
extern u8 CCrimeController_Dtor[];

u32 data_021313c4[7] = {0x43433631, 0x656D6972, 0x746E6F43, 0x6C6C6F72, 0x00007265, 0x00000000, (u32) &data_021313b8};
u32 CCrimeController_vtable[8] = {(u32) &CCrimeController_Dtor,      (u32) &CCrimeController_DeletingDtor,
                                  (u32) &CCrimeController_Update,    (u32) &CCrimeController_SetParams,
                                  (u32) &CCrimeController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CCrimeController_OnMessage};
