#include "m2c.h"
extern u8 CModelAnimActor_Dtor[];
extern u8 CModelAnimActor_DeletingDtor[];
extern u8 CModelAnimActor_Update[];
extern u8 CModelAnimActor_Draw[];
extern u8 CActorPhysics_SetAnimCollision[];
extern u8 CModelAnimActor_UpdateCollision[];
u32 CModelAnimActor_vtable[6] = {(u32) &CModelAnimActor_Dtor,           (u32) &CModelAnimActor_DeletingDtor,
                                 (u32) &CModelAnimActor_Update,         (u32) &CModelAnimActor_Draw,
                                 (u32) &CActorPhysics_SetAnimCollision, (u32) &CModelAnimActor_UpdateCollision};
