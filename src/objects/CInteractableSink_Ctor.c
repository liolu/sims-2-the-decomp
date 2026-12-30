/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 IPocketable_vtable[];
extern u8 CInteractableSink_vtable[];
extern u8 data_02134708[];

void IInteractablePlaceable_Ctor(void *a, void *b, s32 c, s32 d);
u8 *ObjectDef_GetObject(void *a);

/* Creates a sink (objects 0xE9 to 0xF4) with the "Wash Hands" action (0x2F). */
void *CInteractableSink_Ctor(void *self, void *owner, void *objectId) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;
    u8 *definition;

    IInteractablePlaceable_Ctor(self, owner, 0, 1);
    *(u8 **) (bytes + 0x4c)   = IPocketable_vtable;
    *(void **) (bytes + 0x50) = objectId;
    definition                = ObjectDef_GetObject(objectId);
    *(s32 *) (bytes + 0x54)   = *(s16 *) (definition + 0xe);
    bytes[0x58]               = 0;
    bytes[0x59]               = 1;
    *(u8 **) bytes            = CInteractableSink_vtable;
    *(u8 **) (bytes + 0x4c)   = data_02134708;
    slot                      = *(s32 *) (bytes + 0x8);
    if (slot > *(s32 *) (bytes + 0xc)) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (bytes + 0xc));
    }
    bytes[0x10 + *(s32 *) (bytes + 0xc)] = 0x2f;
    *(s32 *) (bytes + 0xc)               = *(s32 *) (bytes + 0xc) + 1;
    *(s32 *) (bytes + 0x8)               = *(s32 *) (bytes + 0x8) + 1;
    return self;
}
