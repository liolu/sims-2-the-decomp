/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

s32 Npc_GetVoiceSound();
void Npc_AddQuest();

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
    s32 w4c;
} FR;

/* Call from a happy guest (text 0x859): a treasure is buried in the desert; creates the 6-hour quest 0x859 (goal
 * 0x83E), message 0x919 if time runs out. */
void GuestEvent_DesertTreasureHappy(u32 guest) {
    FR quest;
    u8 *npc;
    GameState *state;
    s32 z;
    HE hi;

    z         = 0;
    hi        = HIV;
    state     = gState;
    npc       = (u8 *) state + 0x21e4 + guest * 0x2c;
    quest.w28 = 0x47;
    quest.w48 = -1;
    quest.w0  = hi;
    quest.w4  = hi;
    quest.w8  = hi;
    quest.w20 = z;
    quest.h24 = z;
    quest.b26 = 1;
    quest.b27 = z;
    quest.wc  = z;
    quest.w10 = z;
    quest.w14 = z;
    quest.w18 = z;
    quest.b1d = z;
    quest.b1c = z;
    quest.b1e = z;
    quest.b1f = z;
    quest.b44 = z;
    quest.h3c = z;
    quest.w2c = z;
    quest.h30 = z;
    quest.h32 = z;
    quest.b34 = z;
    quest.b35 = 1;
    quest.b36 = z;
    quest.w38 = z;
    quest.w0  = state->now + 0x5460;
    quest.b36 = 1;
    quest.b35 = 1;
    quest.b34 = z;
    quest.w2c = 0x859;
    quest.w48 = 0x83e;
    quest.w28 = Npc_GetVoiceSound(npc, 7, 1, z);
    quest.w20 = 0x919;
    quest.h24 = guest;
    Npc_AddQuest(gState->npcs, &quest, 0x21e4, gState);
}
