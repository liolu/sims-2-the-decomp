#include "m2c.h"

typedef struct Func020C409CObj {
    s16 unk_00;
    u8 unk_02[0x2];
    s32 unk_04;
} Func020C409CObj;

/* Writes command (+4) and random seed seed (+0) to send: 3, 4, 5 start a game, 6 cancels, 13 = searching. */
void WirelessPacket_SetCommand(void *packet, s32 command, s16 seed) {
    Func020C409CObj *obj = packet;

    obj->unk_04 = command;
    obj->unk_00 = seed;
}
