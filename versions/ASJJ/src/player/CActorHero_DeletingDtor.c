/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK CActorCharacter_BaseDtor();
extern M2C_UNK CActorHero_vtable;

/* Destroys CActorHero: cleans up the character, then frees the memory (0x244 bytes). */
M2C_UNK **CActorHero_DeletingDtor(M2C_UNK **self) {
    *self = &CActorHero_vtable;
    CActorCharacter_BaseDtor();
    Mem_Delete(self);
    return self;
}
