/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractableSkillpoint_vtable[];

/* Creates a skill point (0x47 creativity, 0x48 business, 0x49 body, 0x4A charisma, 0x4B mechanical) with the pick
 * up action (1). */
void CInteractableSkillpoint_Ctor(u8 *self, s32 owner) {
    s32 moved;
    u8 *entry;
    u8 *bytes = (u8 *) self;
    s32 slot;

    *(u32 *) (self + 0x0)                                = (u32) IInteractable_vtable;
    *(s32 *) (self + 0x4)                                = owner;
    ((CInteractableSkillpoint *) self)->actionCount      = 0;
    ((CInteractableSkillpoint *) self)->insertIndex      = 0;
    ((CInteractableSkillpoint *) self)->savedActionCount = 0;
    ((CInteractableSkillpoint *) self)->unk_1C           = 1;
    *(u32 *) (self + 0x0)                                = (u32) CInteractableSkillpoint_vtable;
    slot                                                 = ((CInteractableSkillpoint *) self)->actionCount;
    if (slot > ((CInteractableSkillpoint *) self)->insertIndex) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableSkillpoint *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableSkillpoint *) self)->insertIndex] = 1;
    ((CInteractableSkillpoint *) self)->insertIndex              = ((CInteractableSkillpoint *) self)->insertIndex + 1;
    ((CInteractableSkillpoint *) self)->actionCount              = ((CInteractableSkillpoint *) self)->actionCount + 1;
}
