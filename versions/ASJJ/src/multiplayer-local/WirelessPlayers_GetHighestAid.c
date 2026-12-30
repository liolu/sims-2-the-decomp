/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns the highest connected player number from the bit mask at +8; 0 = the host is alone. */
s32 WirelessPlayers_GetHighestAid(void *players) {
    s32 var_ip;
    s32 var_r0;

    var_r0 = 0;
    var_ip = 0;
    do {
        if (M2C_FIELD(players, u16 *, 8) & (1 << var_ip)) {
            var_r0 = var_ip;
        }
        var_ip += 1;
    } while (var_ip < 0x10);
    return var_r0;
}
