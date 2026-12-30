/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CObjBgCollision_FreeShapes(s32);
M2C_UNK __cxa_vec_delete(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK Collision_TranslateGroupDtor;

/* Frees the loaded animated collision track and resets its frame and entry counts. */
void CollisionAnim_Unload(void *data, s32 actorAddr) {
    s32 groups;

    CObjBgCollision_FreeShapes(actorAddr + 0x24);
    groups = M2C_FIELD(data, s32 *, 0);
    if (groups != 0) {
        __cxa_vec_delete(groups, 8, 8, &Collision_TranslateGroupDtor);
    }
    M2C_FIELD(data, s32 *, 0)  = 0;
    M2C_FIELD(data, s8 *, 0xA) = 0;
}
