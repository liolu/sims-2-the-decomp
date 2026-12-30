/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

s32 Mem_NewArray(s32, M2C_UNK, M2C_UNK);
M2C_UNK CollisionFade_CollectNodes(void *, M2C_UNK);
s32 __cxa_vec_newinit(s32, u8, M2C_UNK, M2C_UNK, M2C_UNK *, s32);
extern M2C_UNK CollisionFadeGroup_Ctor;

/* Allocates one 0x14-byte entry per node of the scenery model, then fills it with the Collision<N>_<M> node
 * groups. */
void CollisionFade_BuildGroups(CollisionFade *fade) {
    u8 nodeCount;
    void *modelRes;

    modelRes  = M2C_FIELD(fade->renderObj, void **, 0x5C);
    nodeCount = M2C_FIELD((modelRes + M2C_FIELD((modelRes + M2C_FIELD(modelRes, u16 *, 0xE)), s32 *, 0xC)), u8 *, 0x17);
    fade->groups =
        __cxa_vec_newinit(Mem_NewArray((nodeCount * 0x14) + 8, 3, 4), nodeCount, 0x14, 8, &CollisionFadeGroup_Ctor, 0);
    fade->groupCount = nodeCount;
    CollisionFade_CollectNodes(fade, 1);
}
