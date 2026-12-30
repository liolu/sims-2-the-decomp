/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Screen_PopCurrent();
M2C_UNK Screen_PushCurrent(M2C_UNK);
M2C_UNK Fire_AddToRoom(s32, s32);
s32 *Npc_FindGuestRoom(s32, M2C_UNK);
extern s32 gState;

/* Call from a flirty guest (text 0x8D2): their room is on fire; adds 5 flames to their room (State+0x4620). */
void GuestEvent_RoomFireFlirty(M2C_UNK npcId) {
    s32 guestRoom;

    Screen_PushCurrent(0);
    guestRoom = *Npc_FindGuestRoom(gState + 0x21DC, npcId);
    Fire_AddToRoom(gState + 0x4620, guestRoom);
    Fire_AddToRoom(gState + 0x4620, guestRoom);
    Fire_AddToRoom(gState + 0x4620, guestRoom);
    Fire_AddToRoom(gState + 0x4620, guestRoom);
    Fire_AddToRoom(gState + 0x4620, guestRoom);
    Screen_PopCurrent();
}
