/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
void Npc_ChooseDestination(void *arg0, s32 arg1);
extern GameState *gState;

/* Distributes the 57 NPCs into rooms at each load and activates the ghost (0x37) if painting 0x5E is hung in a
 * bedroom. */
void Npc_AssignRooms(u8 *table) {
    s32 npcId;
    s32 hasPainting;
    s32 k;
    s32 i;
    u8 *room;
    s32 itemCount;
    s32 isLodged;
    s32 npcState;
    u8 j;
    s32 zero;
    s32 one;
    s32 lobbyRoom;
    s32 rentalSize;
    u8 *record;
    u8 *rental;

    hasPainting = 0;
    room        = gState->hotel;
    for (k = 0; k < 6; k++) {
        itemCount = *(s32 *) (room + 0x54);
        for (i = 0; i < itemCount; i++) {
            if (room[i * 4] == 0x5E) {
                hasPainting = 1;
                goto found_it;
            }
        }
        room += 0x58;
    }
    hasPainting = 0;
found_it:
    if (hasPainting != 0) {
        *(s32 *) (table + 0x984) = 3;
    } else {
        *(s32 *) (table + 0x984) = 8;
    }
    npcId      = 0;
    record     = table;
    zero       = 0;
    one        = 1;
    lobbyRoom  = 0xD;
    rentalSize = 0x4C;
    do {
        npcState = *(s32 *) (record + 0x10);
        if ((npcState == 3) || (npcState == 5) || (npcState == 0xA)) {
            isLodged = zero;
            j        = (u8) zero;
            do {
                rental = table + j * rentalSize;
                if ((rental[0xA41] != 0) && (rental[0xA40] != 0)) {
                    if (npcId == (s32) * (u16 *) (rental + 0xA00 + 0x3C)) {
                        *(s32 *) (record + 4) = (s32) * (u16 *) (rental + 0xA00 + 0x3E);
                        isLodged              = one;
                        break;
                    }
                }
                j = j + 1;
            } while (j < 0xA);
            if (isLodged == 0) {
                Npc_ChooseDestination(table, npcId);
            }
        } else {
            if ((u32) (npcState - 1) <= 1U) {
                *(s32 *) (record + 4) = lobbyRoom;
            }
        }
        npcId += 1;
        record += 0x2C;
    } while (npcId < 0x39);
}
