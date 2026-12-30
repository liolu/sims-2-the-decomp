/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02130dcc[];
extern u8 CController_OnDeactivate[];
extern u8 CController_OnActivate[];
extern u8 CTrashController_Dtor[];
extern u8 CTrashController_DeletingDtor[];
extern u8 CTrashController_GetParams[];
extern u8 CTrashController_OnMessage[];
extern u8 CTrashController_Update[];
extern u8 CTrashController_SetParams[];

u32 data_02130dd8[7] = {0x54433631, 0x68736172, 0x746E6F43, 0x6C6C6F72, 0x00007265, 0x00000000, (u32) &data_02130dcc};
u32 CTrashController_vtable[8] = {(u32) &CTrashController_Dtor,      (u32) &CTrashController_DeletingDtor,
                                  (u32) &CTrashController_Update,    (u32) &CTrashController_SetParams,
                                  (u32) &CTrashController_GetParams, (u32) &CController_OnDeactivate,
                                  (u32) &CController_OnActivate,     (u32) &CTrashController_OnMessage};
