/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

/* Removes furniture objectSlot from the current guest room (+0x2E0) and its actor from the list at +0x2E4, then
 * updates the counts. */
void Hotel_RemoveObjectFromCurrentRoom(HotelData *hotel, s32 objectSlot) {
    u8 *room;
    u8 *item;
    u8 *temp_lr;
    u8 *temp_r6;
    u8 *temp_r7;
    s32 slot;
    s32 nextSlot;
    s32 category;
    u8 *counts;

    slot = objectSlot;
    room = (u8 *) hotel + (hotel->currentRoom * 0x58);
    item = *(u8 **) (*(u8 **) ((u8 *) hotel + (slot * 4) + 0x2E4) + 0x130);
    if (slot < (*(s32 *) (room + 0x54) - 1)) {
        do {
            nextSlot                   = slot + 1;
            temp_r7                    = room + (nextSlot * 4);
            temp_r6                    = room + (slot * 4);
            temp_r6[0]                 = temp_r7[0];
            temp_lr                    = (u8 *) hotel + (slot * 4);
            temp_r6[1]                 = temp_r7[1];
            slot                       = nextSlot;
            temp_r6[2]                 = temp_r7[2];
            temp_r6[3]                 = temp_r7[3];
            *(s32 *) (temp_lr + 0x2E4) = *(s32 *) ((u8 *) hotel + (nextSlot * 4) + 0x2E4);
        } while (nextSlot < (*(s32 *) (room + 0x54) - 1));
    }
    category                           = *(s32 *) (item + 0x2C);
    counts                             = room + 0x38;
    *(s32 *) (counts + (category * 4)) = *(s32 *) (counts + (category * 4)) - 1;
    *(s32 *) (room + 0x54)             = *(s32 *) (room + 0x54) - 1;
}
