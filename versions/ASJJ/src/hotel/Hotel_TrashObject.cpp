/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void *Interactable_Create(s32 a, s32 b);
extern "C" void *__dynamic_cast(void *a, void *b, void *c, s32 d);
extern "C" u8 data_0212f8e8[];
extern "C" u8 data_0213229c[];
extern "C" s32 gGuisseppiObjectActions[];
extern "C" s8 data_0211d344[];
extern "C" s32 gGuestRooms[];
extern "C" u8 *gWorld;

/* Replaces furniture objectSlot of guest room roomIndex with debris (object 6 to 11 depending on its size);
 * refused in the room where the player is. */
extern "C" s32 Hotel_TrashObject(u8 *hotel, s32 roomIndex, s32 objectSlot) {
    u8 *world;
    u8 *roomData;
    volatile s32 *entry;
    s32 tk;
    s32 entryIndex;
    s32 objectId;
    s32 trashKind;
    VA *item;
    u8 *res;
    s32 isLarge;
    s32 category;

    world    = gWorld;
    roomData = hotel + roomIndex * 0x58;
    if (*(s32 *) (world + 0xF4) == gGuestRooms[roomIndex]) {
        return 0;
    }
    if (*(s32 *) (roomData + 0x54) == 0) {
        return 0;
    }
    objectId   = *(u8 *) (roomData + objectSlot * 4);
    entryIndex = 0;
    entry      = gGuisseppiObjectActions;
    while (*entry != 0x14B) {
        if (objectId == *entry) {
            break;
        }
        entry += 3;
        entryIndex++;
    }
    tk = entryIndex * 12;
    if (*(s32 *) ((u8 *) gGuisseppiObjectActions + tk) == 0x14B || (trashKind = *(s8 *) ((u8 *) data_0211d344 + tk)) < 0) {
        return 0;
    }
    item = (VA *) Interactable_Create(objectId, 0);
    res  = (u8 *) item;
    if (item != 0) {
        res = (u8 *) __dynamic_cast(item, data_0212f8e8, data_0213229c, -1);
    }
    category = *(s32 *) (res + 0x2C);
    isLarge  = (*(s32 *) (res + 0x30) == 1);
    if (item != 0) {
        item->f1();
    }
    *(u8 *) (roomData + (objectSlot << 2))    = (u8) (trashKind + 6 + isLarge * 3);
    *(s32 *) (roomData + 0x38 + category * 4) = *(s32 *) (roomData + 0x38 + category * 4) - 1;
    *(s32 *) (roomData + 0x38)                = *(s32 *) (roomData + 0x38) + 1;
    return 1;
}
