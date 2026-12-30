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
extern u8 *gState;

/* Creates a one-hour quest with 4 aliens in room room (id 0x851, NPC 0x20 Burple, reinforcement planned after 5
 * hours), with no displayed goal; started in nine rooms after the Movies/Alien video. */
void NpcTask_AddAlienVisitors(s16 room) {
    Blk quest;
    GameState *state;

    ((u8 *) state) = gState;
    quest.f0       = 0x80000000;
    quest.f4       = 0x80000000;
    quest.f8       = 0x80000000;
    quest.f20      = 0;
    quest.h24      = 0;
    quest.c26      = 1;
    quest.c27      = 0;
    quest.f28      = 0x47;
    quest.fc       = 0;
    quest.f10      = 0;
    quest.f14      = 0;
    quest.f18      = 0;
    quest.c1d      = 0;
    quest.c1c      = 0;
    quest.c1e      = 0;
    quest.c1f      = 0;
    quest.c44      = 0;
    quest.h3c      = 0;
    quest.f2c      = 0;
    quest.h30      = 0;
    quest.h32      = 0;
    quest.c34      = 0;
    quest.c35      = 1;
    quest.c36      = 0;
    quest.f38      = 0;
    quest.f48      = -1;
    quest.f0       = state->now + 0xe10;
    quest.f4       = state->now + 0x4650;
    quest.f2c      = 0x851;
    quest.c35      = 1;
    quest.f38      = 7;
    quest.h30      = 0x20;
    quest.h32      = room;
    quest.h3c      = 4;
    Npc_AddQuest(state->npcs, &quest);
}
