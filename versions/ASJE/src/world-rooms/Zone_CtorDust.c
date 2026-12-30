/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Zone_BaseCtor();

/* Constructor of a type 1 zone, where the game spawns the dust piles (object 0x100). */
void *Zone_CtorDust(void *arg0) {
    Zone_BaseCtor();
    M2C_FIELD(arg0, s8 *, 0x18) = 1;
    return arg0;
}
