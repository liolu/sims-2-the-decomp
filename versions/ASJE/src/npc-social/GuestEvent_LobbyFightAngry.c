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

typedef struct {
    u8 pad[0x10];
    s32 h;
    s32 m;
    s32 s;
} Clock;

void Npc_SetMood(void *, u8, s32);
void Npc_AddQuest(void *, Blk *);
s32 FX_ModS32(s32 a, s32 b);
extern GameState *gState;

/* Call from an angry guest (text 0x896), who is going after target: both get angry and are placed in the lobby
 * (room 13), one-hour quest 0x896. */
void GuestEvent_LobbyFightAngry(s32 caller, s32 target) {
    Blk quest1;
    Blk quest2;
    GameState *base;
    Clock *c;
    s32 hour, minute, second;

    Npc_SetMood((u8 *) gState + 0x21dc + target * 0x2c, 1, 0);
    Npc_SetMood((u8 *) gState + 0x21dc + caller * 0x2c, 1, 0);

    base       = gState;
    quest1.f0  = 0x80000000;
    quest1.f4  = 0x80000000;
    quest1.f8  = 0x80000000;
    quest1.f20 = 0;
    quest1.h24 = 0;
    quest1.c26 = 1;
    quest1.c27 = 0;
    quest1.f28 = 0x47;
    quest1.fc  = 0;
    quest1.f10 = 0;
    quest1.f14 = 0;
    quest1.f18 = 0;
    quest1.c1d = 0;
    quest1.c1c = 0;
    quest1.c1e = 0;
    quest1.c1f = 0;
    quest1.c44 = 0;
    quest1.h3c = 0;
    quest1.f2c = 0;
    quest1.h30 = 0;
    quest1.h32 = 0;
    quest1.c34 = 0;
    quest1.c35 = 1;
    quest1.c36 = 0;
    quest1.f38 = 0;
    quest1.f48 = -1;
    quest1.f0  = base->now + 0xe10;
    quest1.c36 = 0;
    quest1.f2c = 0x896;
    quest1.c34 = 1;
    quest1.h32 = 0xd;
    quest1.h30 = caller;
    Npc_AddQuest(gState->npcs, &quest1);

    quest2.f0  = 0x80000000;
    quest2.f4  = 0x80000000;
    quest2.f8  = 0x80000000;
    quest2.f20 = 0;
    quest2.h24 = 0;
    quest2.c26 = 1;
    quest2.c27 = 0;
    quest2.f28 = 0x47;
    quest2.fc  = 0;
    quest2.f10 = 0;
    quest2.f14 = 0;
    quest2.f18 = 0;
    quest2.c1d = 0;
    quest2.c1c = 0;
    quest2.c1e = 0;
    quest2.c1f = 0;
    quest2.c44 = 0;
    quest2.h3c = 0;
    quest2.f2c = 0;
    quest2.h30 = 0;
    quest2.h32 = 0;
    quest2.c34 = 0;
    quest2.c35 = 1;
    quest2.c36 = 0;
    quest2.f38 = 0;
    quest2.f48 = -1;
    c          = (Clock *) gState->date;
    hour       = c->h + 1;
    second     = c->s;
    minute     = c->m;
    if (quest2.f0 < 0) {
        quest2.f0 -= FX_ModS32(quest2.f0 + 0x80000000, 86400);
    } else {
        quest2.f0 -= FX_ModS32(quest2.f0, 86400);
    }
    quest2.f0 += second + (minute * 60 + hour * 3600);
    quest2.c36 = 0;
    quest2.f2c = 0x896;
    quest2.c34 = 1;
    quest2.h32 = 0xd;
    quest2.h30 = target;
    Npc_AddQuest(gState->npcs, &quest2);
}
