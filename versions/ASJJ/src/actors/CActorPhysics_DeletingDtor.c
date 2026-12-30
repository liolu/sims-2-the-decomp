/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK CActor_BaseDtor();
M2C_UNK CObjBgCollision_Dtor();
M2C_UNK Collision_FreeTranslateData();
M2C_UNK Mem_Delete();
extern M2C_UNK CActorPhysics_vtable;

/* CActorPhysics deleting destructor: frees the actor's collisions, then its memory. */
M2C_UNK **CActorPhysics_DeletingDtor(M2C_UNK **self) {
    *self = &CActorPhysics_vtable;
    Collision_FreeTranslateData((u8 *) self + 0x68);
    CObjBgCollision_Dtor((u8 *) self + 0x24);
    CActor_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
