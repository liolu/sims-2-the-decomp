/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021301b0[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CGhostController_Dtor[];
extern u8 CGhostController_DeletingDtor[];
extern u8 CGhostController_GetParams[];
extern u8 CGhostController_OnMessage[];
extern u8 CGhostController_Update[];
extern u8 CGhostController_SetParams[];

u32 data_021301bc[7] = {0x47433631, 0x74736F68, 0x746E6F43, 0x6C6C6F72, 0x00007265, 0x00000000, (u32) &data_021301b0};
u32 CGhostController_vtable[8] = {(u32) &CGhostController_Dtor,      (u32) &CGhostController_DeletingDtor,
                                  (u32) &CGhostController_Update,    (u32) &CGhostController_SetParams,
                                  (u32) &CGhostController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CGhostController_OnMessage};
