#include "m2c.h"

M2C_UNK __cxa_vec_cleanup(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK gActorListsOther;
extern M2C_UNK CListManager_Dtor;

/* Destroys the lists stored in gActorListsOther; their exact role is unknown. */
void ActorList_DestroyOtherLists(void) {
    __cxa_vec_cleanup(&gActorListsOther, 2, 0x34, &CListManager_Dtor);
}
