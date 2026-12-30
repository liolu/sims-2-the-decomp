/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021312b4[];
extern u8 data_02131310[];
extern u8 data_02131344[];
extern u8 data_021313a0[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CCollisionTranslateSphere_Parse[];

u32 CCollisionTranslateSphere_vtable[1] = {(u32) &CCollisionTranslateSphere_Parse};
u32 data_021312c8[3]                    = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131344, (u32) &data_021312b4};
u32 data_021312d4[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_021313a0, (u32) &data_021312b4, 0x00000000,
                        (u32) &data_02131310};
