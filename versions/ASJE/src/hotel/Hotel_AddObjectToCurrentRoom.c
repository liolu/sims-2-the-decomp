/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
typedef struct {
    u8 a, b, c, d;
} B4;

/* Adds furniture furniture (4 bytes: furniture, x, y, direction) to the current room, keeps its actor from item
 * and increments the counts. */
void Hotel_AddObjectToCurrentRoom(HotelData *hotel, B4 furniture, u8 *item) {
    u8 *room;
    u8 *q;
    s32 count;
    s32 *categoryCounts;
    s32 category;

    room                                                         = (u8 *) hotel + hotel->currentRoom * 0x58;
    count                                                        = *(s32 *) (room + 0x54);
    categoryCounts                                               = (s32 *) (room + 0x38);
    q                                                            = room + count * 4;
    *q                                                           = furniture.a;
    q[1]                                                         = furniture.b;
    q[2]                                                         = furniture.c;
    q[3]                                                         = furniture.d;
    *(s32 *) ((u8 *) hotel + *(s32 *) (room + 0x54) * 4 + 0x2E4) = *(s32 *) (item + 4);
    category                                                     = *(s32 *) (item + 0x2C);
    categoryCounts[category]                                     = categoryCounts[category] + 1;
    *(s32 *) (room + 0x54)                                       = *(s32 *) (room + 0x54) + 1;
}
