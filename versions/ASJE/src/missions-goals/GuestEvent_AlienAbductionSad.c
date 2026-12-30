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

/* Call from a sad guest (text 0x877): aliens abduct them; one-hour quest 0x877 (goal 0x841) in the desert (room 9)
 * against 4 aliens, message 0x91C on failure. */
void GuestEvent_AlienAbductionSad(s32 guest) {
    u8 buf[0x4C];
    u8 *obj;
    u8 *elem;
    HE h = HIV;
    ZE z = ZV;
    KE k = KV;
    ME m = MV;

    *(s32 *) (buf + 0x28) = k;
    *(s32 *) (buf + 0x48) = m;
    *(s32 *) (buf + 0x00) = h;
    *(s32 *) (buf + 0x04) = h;
    *(s32 *) (buf + 0x08) = h;
    *(s32 *) (buf + 0x20) = z;
    *(u16 *) (buf + 0x24) = 0;
    *(u8 *) (buf + 0x26)  = 1;
    *(u8 *) (buf + 0x27)  = 0;
    *(s32 *) (buf + 0x0C) = z;
    *(s32 *) (buf + 0x10) = z;
    *(s32 *) (buf + 0x14) = z;
    *(s32 *) (buf + 0x18) = z;
    *(u8 *) (buf + 0x1D)  = 0;
    *(u8 *) (buf + 0x1C)  = 0;
    *(u8 *) (buf + 0x1E)  = 0;
    *(u8 *) (buf + 0x1F)  = 0;
    *(u8 *) (buf + 0x44)  = 0;
    *(u16 *) (buf + 0x3C) = 0;
    *(s32 *) (buf + 0x2C) = z;
    *(u16 *) (buf + 0x30) = 0;
    *(u16 *) (buf + 0x32) = 0;
    *(u8 *) (buf + 0x34)  = 0;
    *(u8 *) (buf + 0x35)  = 1;
    *(u8 *) (buf + 0x36)  = 0;
    *(s32 *) (buf + 0x38) = z;

    elem                  = (u8 *) gState + 0x21DC + (s32) guest * 0x2C;
    *(s32 *) (buf + 0x00) = gState->now + 0xE10;
    *(u8 *) (buf + 0x36)  = 1;
    *(u8 *) (buf + 0x35)  = 1;
    *(s32 *) (buf + 0x2C) = 0x877;
    *(u8 *) (buf + 0x34)  = 1;
    *(u16 *) (buf + 0x32) = 9;
    *(u16 *) (buf + 0x30) = (u16) guest;
    *(s32 *) (buf + 0x38) = 3;
    *(s32 *) (buf + 0x48) = 0x841;
    *(u16 *) (buf + 0x3C) = 4;
    *(s32 *) (buf + 0x28) = (s32) Npc_GetVoiceSound(elem, 7, 1, 4);
    *(s32 *) (buf + 0x20) = 0x91C;
    *(u16 *) (buf + 0x24) = (u16) guest;
    obj                   = gState->npcs;
    Npc_AddQuest(obj, buf);
}
