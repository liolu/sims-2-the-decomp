/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_Remove(s32, M2C_UNK **);
extern M2C_UNK CActor_vtable;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* CActor complete destructor: removes the actor from the current screen's list without freeing its memory. */
M2C_UNK **CActor_Dtor(M2C_UNK **self) {
    *self = &CActor_vtable;
    CListManager_Remove((gScreen * 0x34) + (s32) &gActorLists, self);
    return self;
}
