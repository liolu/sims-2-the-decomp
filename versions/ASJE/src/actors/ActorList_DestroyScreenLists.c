#include "m2c.h"

M2C_UNK __cxa_vec_cleanup(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK gActorLists;
extern M2C_UNK CListManager_Dtor;

/* Destroys the actor lists of both screens stored in gActorLists. */
void ActorList_DestroyScreenLists(void) {
    __cxa_vec_cleanup(&gActorLists, 2, 0x34, &CListManager_Dtor);
}
