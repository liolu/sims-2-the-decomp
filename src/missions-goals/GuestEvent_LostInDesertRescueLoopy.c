/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 Npc_GetVoiceSound(void *, s32, s32, s32);
M2C_UNK Npc_AddQuest(void *, void *);
extern GameState *gState;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 f12;
    s32 f16;
    s32 f20;
    s32 f24;
    u8 b28;
    u8 b29;
    u8 b30;
    u8 b31;
    s32 f32;
    s16 f36;
    u8 b38;
    u8 b39;
    s32 f40;
    s32 f44;
    s16 f48;
    s16 f50;
    u8 b52;
    u8 b53;
    u8 b54;
    s32 f56;
    s16 f60;
    u8 pad62[2];
    s32 pad64;
    u8 b68;
    u8 pad69[3];
    s32 f72;
} A11Blk2;

/* Call from a loopy guest (text 0x8B8): they are lost in the desert; one-hour quest 0x8B8 (goal 0x845), puts the
 * guest in room 9, message 0x91F on failure. */
void GuestEvent_LostInDesertRescueLoopy(s32 guest) {
    A11Blk2 quest;
    GameState *state;
    u8 *npc;

    state     = gState;
    npc       = (u8 *) state + 0x21DC + guest * 0x2C;
    quest.f0  = 0x80000000;
    quest.f4  = 0x80000000;
    quest.f8  = 0x80000000;
    quest.f32 = 0;
    quest.f36 = 0;
    quest.b38 = 1;
    quest.b39 = 0;
    quest.f40 = 0x47;
    quest.f72 = -1;
    quest.f12 = 0;
    quest.f16 = 0;
    quest.f20 = 0;
    quest.f24 = 0;
    quest.b29 = 0;
    quest.b28 = 0;
    quest.b30 = 0;
    quest.b31 = 0;
    quest.b68 = 0;
    quest.f60 = 0;
    quest.f44 = 0;
    quest.f48 = 0;
    quest.f50 = 0;
    quest.b52 = 0;
    quest.b53 = 1;
    quest.b54 = 0;
    quest.f56 = 0;
    quest.f0  = state->now + 0xE10;
    quest.b54 = 1;
    quest.b53 = 1;
    quest.f44 = 0x8B8;
    quest.b52 = 1;
    quest.f50 = 9;
    quest.f48 = guest;
    quest.f56 = 2;
    quest.f72 = 0x845;
    quest.f40 = Npc_GetVoiceSound(npc, 5, 1, 0x845);
    quest.f32 = 0x91F;
    quest.f36 = guest;
    Npc_AddQuest(gState->npcs, &quest);
}
