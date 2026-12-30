/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212fa18[];
extern u8 data_0212fc5c[];
extern u8 CActorMapExit_Dtor[];
extern u8 CActorMapExit_DeletingDtor[];
extern u8 CActorMapExit_Update[];
extern u8 CModelAnimActor_Draw[];
extern u8 CModelAnimActor_UpdateCollision[];
extern u8 CActorPhysics_SetAnimCollision[];

u32 data_0212fc78[6]        = {0x41433331, 0x726F7463, 0x4570614D, 0x00746978, 0x00000000, (u32) &data_0212fc5c};
u32 CActorMapExit_vtable[8] = {(u32) &CActorMapExit_Dtor,
                               (u32) &CActorMapExit_DeletingDtor,
                               (u32) &CActorMapExit_Update,
                               (u32) &CModelAnimActor_Draw,
                               (u32) &CActorPhysics_SetAnimCollision,
                               (u32) &CModelAnimActor_UpdateCollision,
                               0x00000000,
                               (u32) &data_0212fa18};
