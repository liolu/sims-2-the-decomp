/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131674[];
extern u8 data_021316e8[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CCollisionTranslateCubeRot_Parse[];

u32 CCollisionTranslateCubeRot_vtable[1] = {(u32) &CCollisionTranslateCubeRot_Parse};
u32 data_021316d0[3]                     = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021316e8, (u32) &data_02131674};
