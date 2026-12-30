/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ObjectDef_GetObject();
M2C_UNK IInteractablePlaceable_Ctor();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableCouch_vtable;
extern M2C_UNK data_02133d74;

/* Creates a seat with "Sit"(9); the couches 0x80 to 0x8F and the benches 0x3A and 0x46 also get"Sleep" (0x0B). */
void *CInteractableCouch_Ctor(void *self, s32 owner, s32 objectId) {
    u8 *p = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 2, 0);
    *(M2C_UNK **) (p + 0x4C) = &IPocketable_vtable;
    *(s32 *) (p + 0x50)      = objectId;
    *(s32 *) (p + 0x54)      = (s32) * (s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    p[0x58]                  = 0;
    p[0x59]                  = 1;
    *(M2C_UNK **) p          = &CInteractableCouch_vtable;
    *(M2C_UNK **) (p + 0x4C) = &data_02133d74;
    slot                     = *(s32 *) (p + 8);
    if (slot > *(s32 *) (p + 0xC)) {
        do {
            entry = p + (slot - 1);
            moved = entry[0x10];
            entry = p + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (p + 0xC));
    }
    p[0x10 + *(s32 *) (p + 0xC)] = 9;
    *(s32 *) (p + 0xC) += 1;
    *(s32 *) (p + 8) += 1;
    if ((objectId == 0x3A) || (objectId == 0x46) || ((objectId >= 0x80) && (objectId <= 0x8F))) {
        slot = *(s32 *) (p + 8);
        if (slot > *(s32 *) (p + 0xC)) {
            do {
                entry = p + (slot - 1);
                moved = entry[0x10];
                entry = p + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > *(s32 *) (p + 0xC));
        }
        p[0x10 + *(s32 *) (p + 0xC)] = 11;
        *(s32 *) (p + 0xC) += 1;
        *(s32 *) (p + 8) += 1;
    }
    return self;
}
