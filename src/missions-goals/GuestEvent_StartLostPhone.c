/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

M2C_UNK Random_Chance();
M2C_UNK Npc_GetVoiceSound();
M2C_UNK Npc_AddQuest();

typedef struct {
    s32 a0, a4, a8, aC, a10, a14, a18;
    u8 b1c, b1d, b1e, b1f;
    s32 a20;
    u16 h24;
    u8 b26, b27;
    s32 a28, a2c;
    u16 h30, h32;
    u8 b34, b35, b36;
    s32 a38;
    u16 h3c;
    s32 a40;
    u8 b44;
    s32 a48;
} S;

/* "I lost my phone" event: one-hour quest 0x867 (goal 0x848) for guest guest, phone in town (room 5) or in the
 * desert (9). */
void GuestEvent_StartLostPhone(u32 guest) {
    S quest;
    quest.a0  = 0x80000000;
    quest.a4  = 0x80000000;
    quest.a8  = 0x80000000;
    quest.a20 = 0;
    quest.h24 = 0;
    quest.b26 = 1;
    quest.a28 = 0x47;
    quest.a48 = -1;
    quest.b27 = 0;
    quest.aC  = 0;
    quest.a10 = 0;
    quest.a14 = 0;
    quest.a18 = 0;
    quest.b1d = 0;
    quest.b1c = 0;
    quest.b1e = 0;
    quest.b1f = 0;
    quest.b44 = 0;
    quest.h3c = 0;
    quest.a2c = 0;
    quest.h30 = 0;
    quest.h32 = 0;
    quest.b34 = 0;
    quest.b35 = 1;
    quest.b36 = 0;
    quest.a38 = 0;
    quest.a0  = *(s32 *) ((u8 *) gState + 0x4000 + 0x80c) + 0xe10;
    quest.b35 = 1;
    quest.b36 = 1;
    quest.b35 = 1;
    quest.a2c = 0x867;
    quest.a48 = 0x848;
    quest.a38 = 5;
    quest.h30 = guest;
    quest.h32 = 5;
    if (Random_Chance(0x32) != 0) {
        quest.h32 = 9;
    }
    quest.a28 = Npc_GetVoiceSound((u8 *) gState + 0x21dc + guest * 0x2c, 7);
    quest.a20 = 0x924;
    quest.h24 = guest;
    Npc_AddQuest(gState->npcs, &quest);
}
