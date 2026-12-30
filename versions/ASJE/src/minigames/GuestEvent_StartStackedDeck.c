/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_AddQuest(void *, s32 *);
extern GameState *gState;

typedef struct {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0c;
    s32 w10;
    s32 w14;
    s32 w18;
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 b1f;
    s32 w20;
    u16 h24;
    u8 b26;
    u8 b27;
    s32 w28;
    s32 w2c;
    u16 h30;
    u16 h32;
    u8 b34;
    u8 b35;
    u8 b36;
    u8 pad37;
    s32 w38;
    u16 h3c;
    u8 pad3e[2];
    u8 pad40[4];
    u8 b44;
    u8 pad45[3];
    s32 w48;
} Blob48;

/* "The casino cards are rigged" event: adds effect 0x86A for one hour to the quest list, with no displayed goal;
 * probably favors the player. */
void GuestEvent_StartStackedDeck(void) {
    Blob48 quest;

    quest.w00 = 0x80000000;
    quest.w04 = 0x80000000;
    quest.w08 = 0x80000000;
    quest.w20 = 0;
    quest.w28 = 0x47;
    quest.w48 = -1;
    quest.h24 = 0;
    quest.b26 = 1;
    quest.b27 = 0;
    quest.w0c = 0;
    quest.w10 = 0;
    quest.w14 = 0;
    quest.w18 = 0;
    quest.b1d = 0;
    quest.b1c = 0;
    quest.b1e = 0;
    quest.b1f = 0;
    quest.b44 = 0;
    quest.h3c = 0;
    quest.w2c = 0;
    quest.h30 = 0;
    quest.h32 = 0;
    quest.b34 = 0;
    quest.b35 = 1;
    quest.b36 = 0;
    quest.w38 = 0;
    quest.w00 = gState->now + 0xE10;
    quest.b35 = 1;
    quest.w2c = 0x86A;
    Npc_AddQuest(gState->npcs, (s32 *) &quest);
}
