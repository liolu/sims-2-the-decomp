/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
M2C_UNK CListManager_Add(s32, void *);
extern M2C_UNK CActor_vtable;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* CActor constructor: sets flags (+4), id (+0xA) and type (+0xC), then adds the actor to the current screen's
 * list. */
void *CActor_Ctor(CActor *self) {
    self->vtable     = &CActor_vtable;
    self->flags      = 0;
    self->id         = 0;
    self->type       = 0;
    self->classLevel = 0;
    self->flags      = self->flags | 1;
    self->unk_8      = 0xFF;
    self->unk_9      = 0xFF;
    CListManager_Add((gScreen * 0x34) + (s32) &gActorLists, self);
    return self;
}
