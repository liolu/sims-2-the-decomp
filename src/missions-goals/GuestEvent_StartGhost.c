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

s32 *Npc_FindGuestRoom(void *, s16);
M2C_UNK Npc_AddQuest(void *, Blk *);
s32 Npc_GetVoiceSound(s32, M2C_UNK);
extern GameState *gState;

/* "The hotel is haunted" event: 24-hour quest 0x863 (goal 0x846) in the room of guest guest, message 0x920 at the
 * end. */
void GuestEvent_StartGhost(s16 guest) {
    Blk quest;
    GameState *state;
    s32 *roomPtr;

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
    quest.f0  = state->now + 0x15180;
    quest.c36 = 1;
    quest.c35 = 1;
    quest.c34 = 1;
    quest.f2c = 0x863;
    quest.f48 = 0x846;
    quest.h30 = guest;
    roomPtr   = Npc_FindGuestRoom(state->npcs, guest);
    quest.h32 = (s16) *roomPtr;
    quest.f28 = Npc_GetVoiceSound((s32) (gState->npcs) + guest * (u32) 0x2C, 7);
    quest.f20 = 0x920;
    quest.h24 = guest;
    Npc_AddQuest(gState->npcs, &quest);
}
