/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_AddQuest(void *, s32 *);
extern void *gState;

/* "Come mix some music" event: adds effect 0x865 for one hour in room 0x1A (Sax Lounge). */
void GuestEvent_StartDanceParty(void) {
    GameState *state;
    u8 quest[0x4C];

    *(s32 *) (quest + 0x0)  = 0x80000000;
    *(s32 *) (quest + 0x4)  = 0x80000000;
    *(s32 *) (quest + 0x8)  = 0x80000000;
    *(s32 *) (quest + 0x20) = 0;
    *(s16 *) (quest + 0x24) = 0;
    *(u8 *) (quest + 0x26)  = 1;
    *(u8 *) (quest + 0x27)  = 0;
    state                   = gState;
    *(s32 *) (quest + 0xC)  = 0;
    *(s32 *) (quest + 0x10) = 0;
    *(s32 *) (quest + 0x14) = 0;
    *(s32 *) (quest + 0x18) = 0;
    *(u8 *) (quest + 0x1D)  = 0;
    *(u8 *) (quest + 0x1C)  = 0;
    *(u8 *) (quest + 0x1E)  = 0;
    *(u8 *) (quest + 0x1F)  = 0;
    *(u8 *) (quest + 0x44)  = 0;
    *(s16 *) (quest + 0x3C) = 0;
    *(s32 *) (quest + 0x2C) = 0;
    *(s16 *) (quest + 0x30) = 0;
    *(s16 *) (quest + 0x32) = 0;
    *(u8 *) (quest + 0x34)  = 0;
    *(u8 *) (quest + 0x35)  = 1;
    *(u8 *) (quest + 0x36)  = 0;
    *(s32 *) (quest + 0x38) = 0;
    *(s32 *) (quest + 0x28) = 0x47;
    *(s32 *) (quest + 0x48) = -1;
    *(s32 *) (quest + 0x0)  = state->now + 0xE10;
    *(u8 *) (quest + 0x35)  = 1;
    *(s32 *) (quest + 0x2C) = 0x865;
    *(s16 *) (quest + 0x32) = 0x1A;
    Npc_AddQuest(state->npcs, (s32 *) quest);
}
