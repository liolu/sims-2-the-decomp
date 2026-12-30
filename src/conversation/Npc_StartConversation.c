/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s16 a;
    u8 b;
    u8 c;
} S4;

typedef union {
    S4 s;
    s32 w;
} U4;

M2C_UNK Game_OpenMenu(s32, s32, s32, s32, s32, s32);
u32 Npc_SetConversation(s32, s32, s32, s32, s32, s32, s32);
extern s32 gGame;
extern GameWorld *gWorld;

/* Opens the conversation assigned to NPC npcId (menu 14), then erases it unless it is marked repeatable (bit 6 of
 * byte +3). */
u32 Npc_StartConversation(s32 table, s32 npcId) {
    U4 listArg;
    U4 optionArg;
    u8 *entry;
    u8 i;
    u32 n;
    u32 t;

    i = 0;
    for (;;) {
        entry = (u8 *) table + i * 4;
        n     = entry[3] << 26;
        if ((u32) npcId == (n >> 26)) {
            break;
        }
        n = i + 1;
        i = (u8) n;
        if (i >= 0x1E) {
            entry = NULL;
            break;
        }
    }
    if (entry == NULL) {
        return n;
    }
    optionArg.s.b = (u8) npcId;
    optionArg.s.a = (s16) entry[1];
    optionArg.s.c &= ~1;
    optionArg.s.c &= ~2;
    optionArg.s.c &= ~4;
    listArg.s.a = (s16) entry[0];
    listArg.s.b = 0;
    listArg.s.c = entry[2];
    Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, listArg.w, optionArg.w);
    t = ((u32) entry[3] << 25) >> 31;
    if (t != 0) {
        return t;
    }
    return Npc_SetConversation(table, npcId, 0xD8, 0x58, 0, 0, 0);
}
