/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Zone_BaseCtor();

/* Constructor of a type 0 zone, where NPCs pick a random point to wander to. */
void *Zone_CtorWander(void *arg0) {
    Zone_BaseCtor();
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    return arg0;
}
