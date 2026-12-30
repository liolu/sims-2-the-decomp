#include "m2c.h"
extern u8 CActorPhysics_Dtor[];
extern u8 CActorPhysics_DeletingDtor[];
extern u8 CActorPhysics_Update[];
extern u8 CActor_Draw[];
extern u8 CActorPhysics_SetAnimCollision[];
extern u8 CActorPhysics_UpdateCollision[];
u32 CActorPhysics_vtable[6] = {
    (u32) &CActorPhysics_Dtor, (u32) &CActorPhysics_DeletingDtor,     (u32) &CActorPhysics_Update,
    (u32) &CActor_Draw,        (u32) &CActorPhysics_SetAnimCollision, (u32) &CActorPhysics_UpdateCollision};
