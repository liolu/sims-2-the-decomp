/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK __register_global_object(M2C_UNK, M2C_UNK *, M2C_UNK *);
M2C_UNK __cxa_vec_ctor(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
extern M2C_UNK data_02139288;
extern M2C_UNK gActorListsOther;
extern M2C_UNK data_027e0008;
extern M2C_UNK gActorLists;
extern M2C_UNK ActorList_DestroyScreenLists;
extern M2C_UNK ActorList_DestroyOtherLists;
extern M2C_UNK CListManager_Dtor;
extern M2C_UNK CListManager_CtorStatic;

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: builds two arrays of 2 list managers of 0x34 bytes (gActorListsOther and gActorLists) and
 * registers their destructors. */
__declspec(INIT) void __sinit_02112834(void) {
    __cxa_vec_ctor(&gActorListsOther, 2, 0x34, &CListManager_CtorStatic, &CListManager_Dtor);
    __register_global_object(0, &ActorList_DestroyOtherLists, &data_02139288);
    __cxa_vec_ctor(&gActorLists, 2, 0x34, &CListManager_CtorStatic, &CListManager_Dtor);
    __register_global_object(0, &ActorList_DestroyScreenLists, &data_027e0008);
}
