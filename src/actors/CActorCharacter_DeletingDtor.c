/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CModelAnimActor_BaseDtor(void *);
M2C_UNK Mem_Delete(void *);
M2C_UNK Bubble_Dtor(void *);
extern M2C_UNK CActorCharacter_vtable;
extern s32 gState;

/* CActorCharacter deleting destructor: cleans up the bubble and model, then frees the character's memory. */
void *CActorCharacter_DeletingDtor(CActorCharacter *self) {
    self->vtable = &CActorCharacter_vtable;
    if (self->type == 2) {
        M2C_FIELD(((self->id * 0x2C) + gState), s32 *, 0x2200) = 0;
    }
    Bubble_Dtor((u8 *) self + 0x214);
    CModelAnimActor_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
