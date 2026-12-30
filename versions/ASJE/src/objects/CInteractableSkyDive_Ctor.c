/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 IInteractableMonthly_vtable;
extern u8 IPocketable_vtable;
extern u8 CInteractableSkyDive_vtable;
extern u8 data_021347e0;
extern void IInteractablePlaceable_Ctor(u8 *a, s32 b, s32 c, s32 d);
extern u8 *ObjectDef_GetObject(s32 a);

/* Creates the "Sky Diving Machine"(fixed object 0xB4) with the"Freefall" action (0x32). */
u8 *CInteractableSkyDive_Ctor(u8 *self, s32 owner) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    u8 *definition;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    *(u8 **) bytes          = &IInteractableMonthly_vtable;
    *(u8 **) (bytes + 0x4c) = &IPocketable_vtable;
    *(s32 *) (bytes + 0x50) = 0xb4;
    definition              = ObjectDef_GetObject(0xb4);
    *(s32 *) (bytes + 0x54) = *(s16 *) (definition + 0xe);
    *(s8 *) (bytes + 0x58)  = 0;
    *(s8 *) (bytes + 0x59)  = 1;
    *(u8 **) bytes          = &CInteractableSkyDive_vtable;
    *(u8 **) (bytes + 0x4c) = &data_021347e0;
    slot                    = *(s32 *) (bytes + 0x8);
    if (slot > *(s32 *) (bytes + 0xc)) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (bytes + 0xc));
    }
    bytes[0x10 + *(s32 *) (bytes + 0xc)] = 0x32;
    *(s32 *) (bytes + 0xc)               = *(s32 *) (bytes + 0xc) + 1;
    *(s32 *) (bytes + 0x8)               = *(s32 *) (bytes + 0x8) + 1;
    return bytes;
}
