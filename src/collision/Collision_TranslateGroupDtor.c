/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);

/* Frees the shape array of a collision group and returns the group. */
s32 *Collision_TranslateGroupDtor(s32 *group) {
    Mem_DeleteArray(*group);
    *group = 0;
    return group;
}
