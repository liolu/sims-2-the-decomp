/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021312b4[];
extern u8 data_02131328[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CCollisionTranslateCubeRot_Parse[];

u32 CCollisionTranslateCubeRot_vtable[1] = {(u32) &CCollisionTranslateCubeRot_Parse};
u32 data_02131310[3]                     = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131328, (u32) &data_021312b4};
