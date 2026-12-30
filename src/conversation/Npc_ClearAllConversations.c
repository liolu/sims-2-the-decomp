/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Empties the 30 conversations (NPC 0x3F, id 0xD8), the 3 requests and the 2 expected gifts. */
void Npc_ClearAllConversations(u8 *table) {
    u8 i;
    u8 j;

    i = 0;
    do {
        u8 *p        = table + i * 4;
        p[3]         = (p[3] & ~0x3F) | 0x3F;
        table[i * 4] = 0xD8;
        i            = i + 1;
    } while (i < 0x1E);
    j = 0;
    do {
        u8 *q   = table + j * 4;
        q[0x78] = 0x3F;
        j       = j + 1;
    } while (j < 3);
    j = 0;
    do {
        u8 *q   = table + j * 4;
        q[0x84] = 0x3F;
        j       = j + 1;
    } while (j < 2);
}
