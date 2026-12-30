/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Elem {
    u8 pad[0x54];
    s32 count;
} Elem;

typedef struct Mgr {
    Elem elems[1];
} Mgr;

typedef struct Tbl {
    u8 pad[4];
} Tbl;

typedef struct Game {
    u8 pad0[0x21dc];
    Tbl tbl;
    u8 pad1[0x41f8 - 0x21e0];
    Mgr mgr;
} Game;

typedef struct Ctx {
    u8 pad[0xf4];
    s32 id;
} Ctx;

extern Game *gState;
extern Ctx *gWorld;

s32 *Npc_FindGuestRoom(Tbl *, s32);
s32 Hotel_FindGuestRoom(s32);
s32 Random_GetRange(s32, s32);
s32 Hotel_TrashObject(Mgr *, s32, s32);

/* Call from an angry guest (text 0x894) who breaks furniture in their room: up to 5 tries on a random object,
 * which becomes debris; nothing if the player is in that room. */
void GuestEvent_BreaksFurnitureAngry(s32 guestId) {
    s32 roomIndex;
    s32 currentRoomId;
    s32 triesLeft;
    Elem *room;

    roomIndex     = Hotel_FindGuestRoom(*Npc_FindGuestRoom(&gState->tbl, guestId));
    room          = &gState->mgr.elems[roomIndex];
    currentRoomId = gWorld->id;
    triesLeft     = 5;

    if (currentRoomId == *Npc_FindGuestRoom(&gState->tbl, guestId)) {
        return;
    }
    if (room->count == 0) {
        return;
    }
    while (triesLeft--) {
        if (Hotel_TrashObject(&gState->mgr, roomIndex, Random_GetRange(0, room->count - 1))) {
            return;
        }
    }
}
