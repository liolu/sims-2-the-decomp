#include "m2c.h"

/* Constructor of a collision shape group: pointer, count and type set to zero. */
void Collision_TranslateGroupCtor(void *group) {
    M2C_FIELD(group, s32 *, 0) = 0;
    M2C_FIELD(group, s8 *, 4)  = 0;
    M2C_FIELD(group, s8 *, 5)  = 0;
    M2C_FIELD(group, s8 *, 6)  = 0;
}
