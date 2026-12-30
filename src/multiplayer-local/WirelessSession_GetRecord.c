/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WH_GetCurrentAid();

/* Returns the packet received from the given player (arg0 session +0x220, 0x44 bytes each); a negative value means
 * this console. */
s32 WirelessSession_GetRecord(s32 arg0, s32 player) {
    s32 index;

    index = player;
    if (index < 0) {
        index = WH_GetCurrentAid();
    }
    return (index * 0x44) + (arg0 + 0x220);
}
