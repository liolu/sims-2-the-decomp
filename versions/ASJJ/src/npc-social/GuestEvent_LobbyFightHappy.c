/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void Npc_SetMood(void *, u8, s32);
void Npc_AddQuest(void *, void *);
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
} Blk;

/* Call from a happy guest (text 0x85D): fight between guests caller and target: both get angry and are placed in
 * the lobby (room 13) for an hour; the second quest gets no deadline (game bug). */
void GuestEvent_LobbyFightHappy(s32 caller, s32 target) {
    Blk quest1;
    Blk quest2;

    Npc_SetMood((u8 *) gState + 0x21e4 + target * 0x2C, 1, 0);
    Npc_SetMood((u8 *) gState + 0x21e4 + caller * 0x2C, 1, 0);
    quest1.f0  = 0x80000000;
    quest1.f4  = 0x80000000;
    quest1.f8  = 0x80000000;
    quest1.f32 = 0;
    quest1.f36 = 0;
    quest1.b38 = 1;
    quest1.b39 = 0;
    quest1.f40 = 0x47;
    quest1.f72 = -1;
    quest1.f12 = 0;
    quest1.f16 = 0;
    quest1.f20 = 0;
    quest1.f24 = 0;
    quest1.b29 = 0;
    quest1.b28 = 0;
    quest1.b30 = 0;
    quest1.b31 = 0;
    quest1.b68 = 0;
    quest1.f60 = 0;
    quest1.f44 = 0;
    quest1.f48 = 0;
    quest1.f50 = 0;
    quest1.b52 = 0;
    quest1.b53 = 1;
    quest1.b54 = 0;
    quest1.f56 = 0;
    quest1.f0  = gState->now + 0xE10;
    quest1.b54 = 0;
    quest1.f44 = 0x85D;
    quest1.b52 = 1;
    quest1.f50 = 13;
    quest1.f48 = caller;
    Npc_AddQuest(gState->npcs, &quest1);
    quest2.f0  = 0x80000000;
    quest2.f4  = 0x80000000;
    quest2.f8  = 0x80000000;
    quest2.f32 = 0;
    quest2.f36 = 0;
    quest2.b38 = 1;
    quest2.b39 = 0;
    quest2.f40 = 0x47;
    quest2.f72 = -1;
    quest2.f12 = 0;
    quest2.f16 = 0;
    quest2.f20 = 0;
    quest2.f24 = 0;
    quest2.b29 = 0;
    quest2.b28 = 0;
    quest2.b30 = 0;
    quest2.b31 = 0;
    quest2.b68 = 0;
    quest2.f60 = 0;
    quest2.f44 = 0;
    quest2.f48 = 0;
    quest2.f50 = 0;
    quest2.b52 = 0;
    quest2.b53 = 1;
    quest2.b54 = 0;
    quest2.f56 = 0;
    quest1.f0  = gState->now + 0xE10;
    quest2.b54 = 0;
    quest2.f44 = 0x85D;
    quest2.b52 = 1;
    quest2.f50 = 13;
    quest2.f48 = target;
    Npc_AddQuest(gState->npcs, &quest2);
}
