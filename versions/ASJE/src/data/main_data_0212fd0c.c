/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212f8cc[];
extern u8 data_0212fcfc[];
extern u8 ClassTypeInfo_vtable[];
extern u8 CActor_Draw[];
extern u8 CActorPhysics_SetAnimCollision[];
extern u8 CActorPhysics_UpdateCollision[];
extern u8 CActorPhysics_Update[];
extern u8 CActorPhysics_DeletingDtor[];
extern u8 CActorPhysics_Dtor[];

u32 data_0212fd0c[4]        = {(u32) &ClassTypeInfo_vtable, (u32) &data_0212fcfc, 0x00000000, (u32) &data_0212f8cc};
u32 CActorPhysics_vtable[6] = {
    (u32) &CActorPhysics_Dtor, (u32) &CActorPhysics_DeletingDtor,     (u32) &CActorPhysics_Update,
    (u32) &CActor_Draw,        (u32) &CActorPhysics_SetAnimCollision, (u32) &CActorPhysics_UpdateCollision};
