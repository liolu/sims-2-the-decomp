/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 v;
    u8 a;
    u8 b;
    u8 f : 6;
    u8 g : 1;
    u8 h : 1;
} E4;

/* Assigns conversation arg2 (0xD8 = erase) to NPC npcId among 30 slots of 4 bytes: secondId = second id (0x58 =
 * none), arg4 = option, repeatable = repeatable, topBit = bit 7. */
void Npc_SetConversation(E4 *table, s32 npcId, s32 arg2, u8 secondId, s32 arg4, u8 repeatable, u8 topBit) {
    u8 i;
    for (i = 0; i < 0x1E; i++) {
        if (npcId == table[i].f) {
            if (arg2 == 0xD8) {
                table[i].f = 0x3F;
                table[i].v = 0xD8;
                table[i].a = 0x58;
                table[i].b = 0;
                table[i].g = 0;
                table[i].h = 0;
                return;
            }
            table[i].f = npcId;
            table[i].v = arg2;
            table[i].a = secondId;
            table[i].b = arg4;
            table[i].g = repeatable;
            table[i].h = topBit;
            return;
        }
    }
    if (arg2 == 0xD8) {
        return;
    }
    for (i = 0; i < 0x1E; i++) {
        if (table[i].f == 0x3F) {
            table[i].f = npcId;
            table[i].v = arg2;
            table[i].a = secondId;
            table[i].b = arg4;
            table[i].g = repeatable;
            table[i].h = topBit;
            return;
        }
    }
}
