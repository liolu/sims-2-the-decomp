/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

s32 Npc_GetVoiceSound();
void Npc_AddQuest();

typedef enum {
    ZV   = 0,
    ZBIG = 0x7fffffff
} ZE;
typedef enum {
    HIV = 0x80000000
} HE;

typedef struct {
    s32 w0, w4, w8, wc, w10, w14, w18;
    u8 b1c, b1d, b1e, b1f;
    s32 w20;
    u16 h24;
    u8 b26, b27;
    s32 w28, w2c;
    u16 h30, h32;
    u8 b34, b35, b36, b37;
    s32 w38;
    u16 h3c, h3e;
    u8 b40, b41, b42, b43;
    u8 b44, b45, b46, b47;
    s32 w48;
} FR;

/* Creates the quest "the rented room needs an item" (id 0xA19, goal 0x850, one hour) for guest guest; object =
 * requested item. On failure, call 0xA18 and departure. */
void NpcTask_AddFurnishRoom(u32 guest, s32 object) {
    FR quest;
    u8 *npc;
    GameState *state;
    ZE z;
    s32 one;
    HE hi;
    s32 k47;
    s32 m1;

    hi        = HIV;
    z         = ZV;
    one       = 1;
    k47       = 0x47;
    m1        = -1;
    state     = gState;
    npc       = (u8 *) state + 0x21dc + guest * 0x2c;
    quest.w28 = k47;
    quest.w48 = m1;
    quest.w0  = hi;
    quest.w4  = hi;
    quest.w8  = hi;
    quest.w20 = z;
    quest.h24 = 0;
    quest.b26 = one;
    quest.b27 = 0;
    quest.wc  = z;
    quest.w10 = z;
    quest.w14 = z;
    quest.w18 = z;
    quest.b1d = 0;
    quest.b1c = 0;
    quest.b1e = 0;
    quest.b1f = 0;
    quest.b44 = 0;
    quest.h3c = 0;
    quest.w2c = z;
    quest.h30 = 0;
    quest.h32 = 0;
    quest.b34 = 0;
    quest.b35 = one;
    quest.b36 = 0;
    quest.w38 = z;
    quest.w0  = state->now + 0xe10;
    quest.h3c = object;
    quest.b36 = one;
    quest.w2c = 0xa19;
    quest.b35 = one;
    quest.w48 = 0x850;
    quest.w38 = 9;
    quest.h30 = guest;
    quest.w28 = Npc_GetVoiceSound(npc, 5, 1, 9);
    quest.w20 = 0xa18;
    quest.h24 = guest;
    Npc_AddQuest(gState->npcs, &quest);
}
