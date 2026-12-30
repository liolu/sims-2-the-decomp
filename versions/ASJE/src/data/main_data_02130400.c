/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021303f4[];
extern u8 CController_OnMessage[];
extern u8 CController_OnDeactivate[];
extern u8 CScaleController_Dtor[];
extern u8 CScaleController_DeletingDtor[];
extern u8 CScaleController_GetParams[];
extern u8 CScaleController_OnActivate[];
extern u8 CScaleController_Update[];
extern u8 CScaleController_SetParams[];

u32 data_02130400[7] = {0x53433631, 0x656C6163, 0x746E6F43, 0x6C6C6F72, 0x00007265, 0x00000000, (u32) &data_021303f4};
u32 CScaleController_vtable[8] = {(u32) &CScaleController_Dtor,       (u32) &CScaleController_DeletingDtor,
                                  (u32) &CScaleController_Update,     (u32) &CScaleController_SetParams,
                                  (u32) &CScaleController_GetParams,  (u32) &CController_OnDeactivate,
                                  (u32) &CScaleController_OnActivate, (u32) &CController_OnMessage};
