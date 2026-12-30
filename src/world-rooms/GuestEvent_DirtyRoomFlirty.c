/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Dust_Add(s32, s32, M2C_UNK);
s32 *Npc_FindGuestRoom(s32, M2C_UNK);
extern s32 gState;

/* Call from a flirty guest (text 0x8D3): their room is dirty; adds 5 dust piles to their room (State+0x4530). */
void GuestEvent_DirtyRoomFlirty(M2C_UNK npcId) {
    s32 guestRoom;

    guestRoom = *Npc_FindGuestRoom(gState + 0x21DC, npcId);
    Dust_Add(gState + 0x4530, guestRoom, 1);
    Dust_Add(gState + 0x4530, guestRoom, 1);
    Dust_Add(gState + 0x4530, guestRoom, 1);
    Dust_Add(gState + 0x4530, guestRoom, 1);
    Dust_Add(gState + 0x4530, guestRoom, 1);
}
