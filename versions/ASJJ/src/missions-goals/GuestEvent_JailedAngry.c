/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s8 c1c;
    s8 c1d;
    s8 c1e;
    s8 c1f;
    s32 f20;
    s16 h24;
    s8 c26;
    s8 c27;
    s32 f28;
    s32 f2c;
    s16 h30;
    s16 h32;
    s8 c34;
    s8 c35;
    s8 c36;
    u8 p37;
    s32 f38;
    s16 h3c;
    u8 p3e[2];
    u8 p40[4];
    s8 c44;
    u8 p45[3];
    s32 f48;
} Blk;

M2C_UNK Npc_AddQuest(void *, Blk *);
s32 Npc_GetVoiceSound(s32, M2C_UNK);
extern GameState *gState;

/* Call from an angry guest (text 0x89C): they are in jail; one-hour quest 0x89C (goal 0x844), puts the guest in
 * the jail (room 14), message 0x91E on failure. */
void GuestEvent_JailedAngry(s16 guest) {
    Blk quest;
    GameState *state;

    state     = gState;
    quest.f0  = 0x80000000;
    quest.f4  = 0x80000000;
    quest.f8  = 0x80000000;
    quest.f20 = 0;
    quest.h24 = 0;
    quest.c26 = 1;
    quest.c27 = 0;
    quest.f28 = 0x47;
    quest.fc  = 0;
    quest.f10 = 0;
    quest.f14 = 0;
    quest.f18 = 0;
    quest.c1d = 0;
    quest.c1c = 0;
    quest.c1e = 0;
    quest.c1f = 0;
    quest.c44 = 0;
    quest.h3c = 0;
    quest.f2c = 0;
    quest.h30 = 0;
    quest.h32 = 0;
    quest.c34 = 0;
    quest.c35 = 1;
    quest.c36 = 0;
    quest.f38 = 0;
    quest.f48 = -1;
    quest.f0  = state->now + 0xe10;
    quest.c36 = 1;
    quest.c35 = 1;
    quest.f2c = 0x89c;
    quest.c34 = 1;
    quest.h32 = 0xe;
    quest.h30 = guest;
    quest.f38 = 4;
    quest.f48 = 0x844;
    quest.f28 = Npc_GetVoiceSound((s32) (gState->npcs) + guest * (u32) 0x2C, 5);
    quest.f20 = 0x91e;
    quest.h24 = guest;
    Npc_AddQuest(gState->npcs, &quest);
}
