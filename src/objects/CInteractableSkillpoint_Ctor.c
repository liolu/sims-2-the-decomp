/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *IInteractable_vtable;
extern void *CInteractableSkillpoint_vtable;

/* Creates a skill point (0x47 creativity, 0x48 business, 0x49 body, 0x4A charisma, 0x4B mechanical) with the pick
 * up action (1). */
void CInteractableSkillpoint_Ctor(void *self, s32 owner) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;

    *(void **) bytes        = &IInteractable_vtable;
    *(s32 *) (bytes + 4)    = owner;
    *(s32 *) (bytes + 8)    = 0;
    *(s32 *) (bytes + 0xC)  = 0;
    *(s32 *) (bytes + 0x14) = 0;
    bytes[0x1C]             = 1;
    *(void **) bytes        = &CInteractableSkillpoint_vtable;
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
    bytes[0x10 + *(s32 *) (bytes + 0xC)] = 1;
    *(s32 *) (bytes + 0xC) += 1;
    *(s32 *) (bytes + 8) += 1;
}
