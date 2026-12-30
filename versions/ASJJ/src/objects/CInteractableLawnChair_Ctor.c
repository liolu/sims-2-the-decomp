/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableLawnChair_vtable;

/* Creates the lawn chair (object 0x38) with the "Sunbathe" action (0x64). */
void CInteractableLawnChair_Ctor(void *self, s32 owner) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;

    *(M2C_UNK **) bytes     = &IInteractable_vtable;
    *(s32 *) (bytes + 4)    = owner;
    *(s32 *) (bytes + 8)    = 0;
    *(s32 *) (bytes + 0xC)  = 0;
    *(s32 *) (bytes + 0x14) = 0;
    bytes[0x1C]             = 1;
    *(M2C_UNK **) bytes     = &CInteractableLawnChair_vtable;
    slot                    = *(s32 *) (bytes + 8);
    if (slot > *(s32 *) (bytes + 0xC)) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > *(s32 *) (bytes + 0xC));
    }
    bytes[0x10 + *(s32 *) (bytes + 0xC)] = 0x64;
    *(s32 *) (bytes + 0xC) += 1;
    *(s32 *) (bytes + 8) += 1;
}
