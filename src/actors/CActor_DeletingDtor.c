/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_Remove(s32, M2C_UNK **);
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CActor_vtable;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* CActor deleting destructor: removes the actor from the screen list, then frees its memory. */
M2C_UNK **CActor_DeletingDtor(M2C_UNK **self) {
    *self = &CActor_vtable;
    CListManager_Remove((gScreen * 0x34) + (s32) &gActorLists, self);
    Mem_Delete(self);
    return self;
}
