/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Zone_BaseCtor();

/* Constructor of a type 0x12 zone, an exit to another room, with no door attached (+0x1C = 0). */
void *ZoneExit_Ctor(void *arg0) {
    Zone_BaseCtor();
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s8 *, 0x18)  = 0x12;
    return arg0;
}
