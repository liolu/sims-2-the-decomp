/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void *Interactable_Create(s32 a, s32 b);
extern "C" void *__dynamic_cast(void *a, void *b, void *c, s32 d);
extern "C" u8 data_0212fde8[];
extern "C" u8 data_021327ac[];

/* Removes furniture objectSlot from guest room roomIndex, shifts the following ones and updates the category count
 * (+0x38) and the total (+0x54). */
extern "C" void Hotel_RemoveObject(u8 *hotel, s32 roomIndex, s32 objectSlot) {
    u8 *roomData;
    VA *item;
    u8 *q;
    s32 category;
    s32 i;
    u8 *d;
    u8 *s;
    s32 j;

    roomData = hotel + roomIndex * 0x58;
    item     = (VA *) Interactable_Create(roomData[objectSlot * 4], 0);
    q        = (u8 *) item;
    if (item != 0) {
        q = (u8 *) __dynamic_cast(item, data_0212fde8, data_021327ac, -1);
    }
    category = *(s32 *) (q + 0x2C);
    if (item != 0) {
        item->f1();
    }
    i = objectSlot;
    if (i < *(s32 *) (roomData + 0x54) - 1) {
        do {
            j    = i + 1;
            s    = roomData + j * 4;
            d    = roomData + i * 4;
            d[0] = s[0];
            d[1] = s[1];
            i    = j;
            d[2] = s[2];
            d[3] = s[3];
        } while (j < *(s32 *) (roomData + 0x54) - 1);
    }
    *(s32 *) (roomData + 0x38 + category * 4) = *(s32 *) (roomData + 0x38 + category * 4) - 1;
    *(s32 *) (roomData + 0x54)                = *(s32 *) (roomData + 0x54) - 1;
}
