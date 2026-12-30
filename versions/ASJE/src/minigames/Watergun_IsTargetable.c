/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 if actor actor can be targeted with the water gun: interaction at +0x130, character (type 2) or fire
 * (object 0x104). */
s32 Watergun_IsTargetable(void *actor) {
    u16 temp_r1;

    if ((M2C_FIELD(actor, s32 *, 0x130) != 0) ||
        ((temp_r1 = M2C_FIELD(actor, u16 *, 0xC), (temp_r1 == 0xB)) && (M2C_FIELD(actor, u16 *, 0xA) == 0x104)) ||
        (temp_r1 == 2)) {
        return 1;
    }
    return 0;
}
