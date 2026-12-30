/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 *gWorld;

/* Removes from the list one dirt pile of the room where the player is, after it has been cleaned. */
void Ick_RemoveOneFromCurrentRoom(u8 *piles) {
    volatile s32 pad[1];
    u8 i;
    u8 *pile;
    GameWorld *world;
    s32 pileRoom;
    s32 playerRoom;

    ((u8 *) world) = gWorld;
    i              = 0;
    do {
        pile = piles + i * 2;
        if (pile[1] != 0) {
            pileRoom   = *(u8 *) ((u32) piles + (i << 1));
            playerRoom = world->roomId;
            if (pileRoom == playerRoom) {
                pile[1] = 0;
                return;
            }
        }
        i = i + 1;
    } while (i < 30);
}
