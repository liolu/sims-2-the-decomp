/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CActorCharacter_Update[];
extern u8 CActorCharacter_DeletingDtor[];
extern u8 CActorCharacter_Dtor[];
extern u8 CModelAnimActor_Draw[];
extern u8 CModelAnimActor_UpdateCollision[];
extern u8 CActorPhysics_SetAnimCollision[];

u32 CActorCharacter_vtable[6] = {(u32) &CActorCharacter_Dtor,           (u32) &CActorCharacter_DeletingDtor,
                                 (u32) &CActorCharacter_Update,         (u32) &CModelAnimActor_Draw,
                                 (u32) &CActorPhysics_SetAnimCollision, (u32) &CModelAnimActor_UpdateCollision};
