/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131674[];
extern u8 data_021316d0[];
extern u8 data_02131704[];
extern u8 data_02131760[];
extern u8 SiClassTypeInfo_vtable[];
extern u8 CCollisionTranslateSphere_Parse[];

u32 CCollisionTranslateSphere_vtable[1] = {(u32) &CCollisionTranslateSphere_Parse};
u32 data_02131688[3]                    = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131704, (u32) &data_02131674};
u32 data_02131694[5] = {(u32) &SiClassTypeInfo_vtable, (u32) &data_02131760, (u32) &data_02131674, 0x00000000,
                        (u32) &data_021316d0};
