/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020C4070Obj {
    u8 unk_00[0x8];
    u16 unk_08;
} Func020C4070Obj;

/* Returns the highest connected player number from the bit mask at +8; 0 = the host is alone. */
s32 WirelessPlayers_GetHighestAid(void *players) {
    Func020C4070Obj *obj = players;
    s32 bit;
    s32 highest;

    highest = 0;
    bit     = 0;
    do {
        if (obj->unk_08 & (1 << bit)) {
            highest = bit;
        }
        bit += 1;
    } while (bit < 0x10);
    return highest;
}
