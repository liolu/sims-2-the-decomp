/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fb10[];
extern u8 CModelAnimActor_Draw[];
extern u8 CModelAnimActor_UpdateCollision[];
extern u8 CModelAnimActor_Update[];
extern u8 CModelAnimActor_DeletingDtor[];
extern u8 CModelAnimActor_Dtor[];
extern u8 CActorPhysics_SetAnimCollision[];

u32 CModelAnimActor_vtable[6] = {(u32) &CModelAnimActor_Dtor,           (u32) &CModelAnimActor_DeletingDtor,
                                 (u32) &CModelAnimActor_Update,         (u32) &CModelAnimActor_Draw,
                                 (u32) &CActorPhysics_SetAnimCollision, (u32) &CModelAnimActor_UpdateCollision};
u32 data_0212fb88[31]         = {0x02A002A0, 0x00EB02A0, 0x000000F8,          0x00D50117, 0x00DC0101, 0x017600DB, 0x000C00EA,
                                 0x00E00250, 0x026E00C3, 0x00D0004C,          0x00E500CA, 0x00CE00D1, 0x02570255, 0x000900DA,
                                 0x00140246, 0x00E102A0, 0x00E40118,          0x001B0258, 0x0116000C, 0x01020002, 0x010E0266,
                                 0x000D00F0, 0x000E000B, 0x001D0018,          0x00030259, 0x025B00EE, 0x00DE00DF, 0x007A0263,
                                 0x00000265, 0x00000000, (u32) &data_0212fb10};
