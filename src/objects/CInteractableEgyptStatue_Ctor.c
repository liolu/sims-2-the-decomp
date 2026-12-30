/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableEgyptStatue_vtable;
extern void *gState;

/* Creates the Egyptian statue (object 0x2A): actions for 1 or 5 gourds depending on the stock (State +0x26) and
 * the limit of 10. */
void CInteractableEgyptStatue_Ctor(u8 *self, s32 owner) {
    GameState *stateBytes;
    s32 offered;
    s32 gourds;
    s32 slot;
    s32 moved;
    u8 *entry;

    *(u32 *) self                                         = (u32) &IInteractable_vtable;
    *(s32 *) (self + 4)                                   = owner;
    ((CInteractableEgyptStatue *) self)->actionCount      = 0;
    ((CInteractableEgyptStatue *) self)->insertIndex      = 0;
    ((CInteractableEgyptStatue *) self)->savedActionCount = 0;
    ((CInteractableEgyptStatue *) self)->unk_1C           = 1;
    *(u32 *) self                                         = (u32) &CInteractableEgyptStatue_vtable;
    ((u8 *) stateBytes)                                   = (u8 *) gState;
    offered                                               = stateBytes->unk_44C8;
    gourds                                                = stateBytes->player[14];
    if (offered >= 10) {
        return;
    }
    if (gourds == 0) {
        return;
    }
    slot = ((CInteractableEgyptStatue *) self)->actionCount;
    if (slot > ((CInteractableEgyptStatue *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableEgyptStatue *) self)->insertIndex);
    }
    self[((CInteractableEgyptStatue *) self)->insertIndex + 0x10] = 0x57;
    ((CInteractableEgyptStatue *) self)->insertIndex              = ((CInteractableEgyptStatue *) self)->insertIndex + 1;
    ((CInteractableEgyptStatue *) self)->actionCount              = ((CInteractableEgyptStatue *) self)->actionCount + 1;
    if (offered + 5 >= 10) {
        return;
    }
    if (gourds < 5) {
        return;
    }
    slot = ((CInteractableEgyptStatue *) self)->actionCount;
    if (slot > ((CInteractableEgyptStatue *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableEgyptStatue *) self)->insertIndex);
    }
    self[((CInteractableEgyptStatue *) self)->insertIndex + 0x10] = 0x58;
    ((CInteractableEgyptStatue *) self)->insertIndex              = ((CInteractableEgyptStatue *) self)->insertIndex + 1;
    ((CInteractableEgyptStatue *) self)->actionCount              = ((CInteractableEgyptStatue *) self)->actionCount + 1;
}
