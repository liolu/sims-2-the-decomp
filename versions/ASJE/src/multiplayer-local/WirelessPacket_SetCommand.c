#include "m2c.h"

/* Writes command (+4) and random seed seed (+0) to send: 3, 4, 5 start a game, 6 cancels, 13 = searching. */
void WirelessPacket_SetCommand(void *packet, s32 command, s16 seed) {
    M2C_FIELD(packet, s32 *, 4) = command;
    M2C_FIELD(packet, s16 *, 0) = seed;
}
