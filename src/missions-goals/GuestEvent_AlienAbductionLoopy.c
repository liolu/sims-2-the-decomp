/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
M2C_UNK Npc_GetVoiceSound(void *, s32, s32, s32);
M2C_UNK Npc_AddQuest();
typedef enum {
    HIV = 0x80000000
} HE;
typedef enum {
    KV = 0x47
} KE;
typedef enum {
    MV = -1
} ME;
typedef enum {
    ZV = 0
} ZE;
extern GameState *gState;

/* Call from a loopy guest (text 0x8B5): aliens abducted them; one-hour quest 0x8B5 (goal 0x841) in the desert
 * (room 9) against 4 aliens, message 0x91C on failure. */
void GuestEvent_AlienAbductionLoopy(s32 guest) {
    u8 quest[0x4C];
    u8 *npcList;
    u8 *npc;
    HE h = HIV;
    ZE z = ZV;
    KE k = KV;
    ME m = MV;

    *(s32 *) (quest + 0x28) = k;
    *(s32 *) (quest + 0x48) = m;
    *(s32 *) (quest + 0x00) = h;
    *(s32 *) (quest + 0x04) = h;
    *(s32 *) (quest + 0x08) = h;
    *(s32 *) (quest + 0x20) = z;
    *(u16 *) (quest + 0x24) = 0;
    *(u8 *) (quest + 0x26)  = 1;
    *(u8 *) (quest + 0x27)  = 0;
    *(s32 *) (quest + 0x0C) = z;
    *(s32 *) (quest + 0x10) = z;
    *(s32 *) (quest + 0x14) = z;
    *(s32 *) (quest + 0x18) = z;
    *(u8 *) (quest + 0x1D)  = 0;
    *(u8 *) (quest + 0x1C)  = 0;
    *(u8 *) (quest + 0x1E)  = 0;
    *(u8 *) (quest + 0x1F)  = 0;
    *(u8 *) (quest + 0x44)  = 0;
    *(u16 *) (quest + 0x3C) = 0;
    *(s32 *) (quest + 0x2C) = z;
    *(u16 *) (quest + 0x30) = 0;
    *(u16 *) (quest + 0x32) = 0;
    *(u8 *) (quest + 0x34)  = 0;
    *(u8 *) (quest + 0x35)  = 1;
    *(u8 *) (quest + 0x36)  = 0;
    *(s32 *) (quest + 0x38) = z;

    npc                     = (u8 *) gState + 0x21DC + (s32) guest * 0x2C;
    *(s32 *) (quest + 0x00) = gState->now + 0xE10;
    *(u8 *) (quest + 0x36)  = 1;
    *(u8 *) (quest + 0x35)  = 1;
    *(s32 *) (quest + 0x2C) = 0x8B5;
    *(u8 *) (quest + 0x34)  = 1;
    *(u16 *) (quest + 0x32) = 9;
    *(u16 *) (quest + 0x30) = (u16) guest;
    *(s32 *) (quest + 0x38) = 3;
    *(s32 *) (quest + 0x48) = 0x841;
    *(u16 *) (quest + 0x3C) = 4;
    *(s32 *) (quest + 0x28) = (s32) Npc_GetVoiceSound(npc, 7, 1, 4);
    *(s32 *) (quest + 0x20) = 0x91C;
    *(u16 *) (quest + 0x24) = (u16) guest;
    npcList                 = gState->npcs;
    Npc_AddQuest(npcList, quest);
}
