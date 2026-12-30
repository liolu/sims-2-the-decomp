/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 IPocketable_vtable;
extern u8 CInteractableTreadmill_vtable;
extern u8 data_02134a28;

void IInteractablePlaceable_Ctor(void *a, void *b, s32 c, s32 d);
s32 ObjectDef_GetObject(void *p);

/* Creates the treadmill (object 0xB7) with the "Run" action (0x21). */
void *CInteractableTreadmill_Ctor(void *self, void *owner, void *objectId) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    *(void **) (bytes + 0x4C) = (void *) &IPocketable_vtable;
    *(void **) (bytes + 0x50) = objectId;
    *(s32 *) (bytes + 0x54)   = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    bytes[0x58]               = 0;
    bytes[0x59]               = 1;
    *(void **) bytes          = (void *) &CInteractableTreadmill_vtable;
    *(void **) (bytes + 0x4C) = (void *) &data_02134a28;
    slot                      = *(s32 *) (bytes + 8);
    if (slot > *(s32 *) (bytes + 0xC)) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (bytes + 0xC));
    }
    bytes[0x10 + *(s32 *) (bytes + 0xC)] = 0x21;
    *(s32 *) (bytes + 0xC) += 1;
    *(s32 *) (bytes + 8) += 1;
    return self;
}
