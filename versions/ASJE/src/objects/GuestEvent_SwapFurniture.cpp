/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 kind;
    u8 pad[3];
} Item;

typedef struct {
    Item items[21];
    s32 count;
} Group;

typedef struct {
    u8 pad[0x41f8];
    Group groups[1];
} Game;

extern "C" {
extern Game *gState;

s32 Npc_FindGuestRoom(s32, s32);
s32 Hotel_FindGuestRoom(s32);
s32 Random_GetRange(s32, s32);
void GuestEvent_SwapFurniture(s32 arg0);
}

/* Randomly replaces each piece of furniture in the room of guest guest with another of the same type (sofa, bed,
 * shower, toilet, sink...), directly in the list at State+0x41F8. */
void GuestEvent_SwapFurniture(s32 guest) {
    s32 roomIndex;
    s32 i;
    u8 itemId;

    roomIndex = Hotel_FindGuestRoom(*(s32 *) Npc_FindGuestRoom((s32) gState + 0x21dc, guest));
    for (i = 0; i < gState->groups[roomIndex].count; i++) {
        itemId = gState->groups[roomIndex].items[i].kind;
        if (itemId >= 0x80 && itemId <= 0x87) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x80, 0x87);
        } else if (itemId >= 0x88 && itemId <= 0x8f) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x88, 0x8f);
        } else if (itemId >= 0x90 && itemId <= 0x94) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x90, 0x94);
        } else if (itemId >= 0x96 && itemId <= 0x9a) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x96, 0x9a);
        } else if (itemId >= 0x9b && itemId <= 0x9f) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x9b, 0x9f);
        } else if (itemId >= 0xb9 && itemId <= 0xc3) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xb9, 0xc3);
            if ((gState->groups[roomIndex].items[i].kind - 0xb9) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0xba && itemId <= 0xc4) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xba, 0xc4);
            if ((gState->groups[roomIndex].items[i].kind - 0xba) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0xc5 && itemId <= 0xcf) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xc5, 0xcf);
            if ((gState->groups[roomIndex].items[i].kind - 0xc5) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0xc6 && itemId <= 0xd0) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xc6, 0xd0);
            if ((gState->groups[roomIndex].items[i].kind - 0xc6) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0xd1 && itemId <= 0xdb) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xd1, 0xdb);
            if ((gState->groups[roomIndex].items[i].kind - 0xd1) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0xd2 && itemId <= 0xdc) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xd2, 0xdc);
            if ((gState->groups[roomIndex].items[i].kind - 0xd2) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0xef && itemId <= 0xf4) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0xef, 0xf4);
        } else if (itemId >= 0x74 && itemId <= 0x7c) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x74, 0x7c);
            if ((gState->groups[roomIndex].items[i].kind - 0x74) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0x75 && itemId <= 0x7d) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x75, 0x7d);
            if ((gState->groups[roomIndex].items[i].kind - 0x75) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0x6a && itemId <= 0x72) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x6a, 0x72);
            if ((gState->groups[roomIndex].items[i].kind - 0x6a) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0x6b && itemId <= 0x73) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x6b, 0x73);
            if ((gState->groups[roomIndex].items[i].kind - 0x6b) % 2) {
                gState->groups[roomIndex].items[i].kind--;
            }
        } else if (itemId >= 0x59 && itemId <= 0x5b) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x6a, 0x5b);
        } else if (itemId >= 0x53 && itemId <= 0x58) {
            gState->groups[roomIndex].items[i].kind = Random_GetRange(0x53, 0x58);
        }
    }
}
