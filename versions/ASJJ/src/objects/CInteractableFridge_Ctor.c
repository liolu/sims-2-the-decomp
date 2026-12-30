/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void IInteractablePlaceable_Ctor(void *, void *, s32, s32);
s32 ObjectDef_GetObject(s32);
extern u8 IPocketable_vtable;
extern u8 CInteractableFridge_vtable;
extern u8 data_02133ae4;

/* Creates a fridge (objects 0x53 to 0x5B) with "Get Food"(0x0F) and"Get Drink" (0x10). */
void *CInteractableFridge_Ctor(void *self, void *owner, s32 objectId) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 insertPos;
    s32 moved;
    u8 *entry;
    u8 *definition;

    IInteractablePlaceable_Ctor(self, owner, 3, 1);
    *(void **) (bytes + 0x4C) = &IPocketable_vtable;
    *(s32 *) (bytes + 0x50)   = objectId;
    definition                = (u8 *) ObjectDef_GetObject(objectId);
    *(s32 *) (bytes + 0x54)   = (s32) * (s16 *) (definition + 0xE);
    *(u8 *) (bytes + 0x58)    = 0;
    *(u8 *) (bytes + 0x59)    = 1;
    *(void **) bytes          = &CInteractableFridge_vtable;
    *(void **) (bytes + 0x4C) = &data_02133ae4;
    slot                      = *(s32 *) (bytes + 8);
    insertPos                 = *(s32 *) (bytes + 0xC);
    if (slot > insertPos) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (bytes + 0xC));
    }
    bytes[0x10 + *(s32 *) (bytes + 0xC)] = 0xF;
    *(s32 *) (bytes + 0xC) += 1;
    *(s32 *) (bytes + 8) += 1;
    slot      = *(s32 *) (bytes + 8);
    insertPos = *(s32 *) (bytes + 0xC);
    if (slot > insertPos) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (bytes + 0xC));
    }
    bytes[0x10 + *(s32 *) (bytes + 0xC)] = 0x10;
    *(s32 *) (bytes + 0xC) += 1;
    *(s32 *) (bytes + 8) += 1;
    return self;
}
