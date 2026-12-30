/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

s32 Random_GetRange();
s32 Npc_GetVoiceSound();
void Npc_AddQuest();

typedef enum {
    ZV = 0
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

/* "The item I brought was stolen" event: one-hour quest 0x870 (goal 0x84A) for guest guest, item object to be
 * found in the desert (room 9) or in town (5). */
void GuestEvent_StartGuestItemTheft(u32 guest, s32 object) {
    FR quest;
    GameState *state;
    ZE z;
    s32 one;
    HE hi;
    s32 k47;
    s32 m1;
    s32 roll;

    hi        = HIV;
    one       = 1;
    z         = ZV;
    k47       = 0x47;
    m1        = -1;
    state     = gState;
    quest.w0  = hi;
    quest.w4  = hi;
    quest.w8  = hi;
    quest.w20 = z;
    quest.h24 = 0;
    quest.b26 = one;
    quest.b27 = 0;
    quest.w28 = k47;
    quest.wc  = z;
    quest.w10 = z;
    quest.w14 = z;
    quest.w18 = z;
    quest.b1d = 0;
    quest.b1c = 0;
    quest.b1e = 0;
    quest.b1f = 0;
    quest.b44 = 0;
    quest.w48 = m1;
    quest.h3c = 0;
    quest.w2c = z;
    quest.h30 = 0;
    quest.h32 = 0;
    quest.b34 = 0;
    quest.b35 = one;
    quest.b36 = 0;
    quest.w38 = z;
    quest.w0  = state->now + 0xe10;
    quest.b36 = one;
    quest.b35 = one;
    quest.w2c = 0x870;
    roll      = Random_GetRange(z, 5);
    switch (roll) {
        case 0:
            quest.h32 = 9;
            break;
        case 1:
            quest.h32 = 5;
            break;
        default:
            quest.h32 = 9;
            break;
    }
    quest.h30 = guest;
    quest.w38 = 6;
    quest.h3c = object;
    quest.w48 = 0x84a;
    quest.w28 = Npc_GetVoiceSound((u8 *) gState + 0x21dc + guest * 0x2c, 5, 6, 0x84a);
    quest.w20 = 0x925;
    quest.h24 = guest;
    Npc_AddQuest(gState->npcs, &quest);
}
