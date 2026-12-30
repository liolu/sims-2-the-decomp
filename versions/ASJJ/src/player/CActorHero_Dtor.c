/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CActorCharacter_BaseDtor();
extern M2C_UNK CActorHero_vtable;

/* Full destructor of CActorHero: restores the vtable and calls the CActorCharacter destructor. */
M2C_UNK **CActorHero_Dtor(M2C_UNK **self) {
    *self = &CActorHero_vtable;
    CActorCharacter_BaseDtor();
    return self;
}
