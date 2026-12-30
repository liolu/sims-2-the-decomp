/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 Pocket_FindItem(u8 *, u32);
extern u8 IInteractable_vtable;
extern u8 CInteractableAlienAutopsy_vtable;
extern u8 gState;

/* Creates the autopsy table: play action (0x28) only if a mummified alien (0x131) is in a pocket, then "How to
 * Play" (0x5D). */
void *CInteractableAlienAutopsy_Ctor(void *self, void *actor) {
    u8 *o = (u8 *) self;
    s32 pocketSlot;
    s32 i;
    s32 insertAt;
    s32 moved;
    u8 *slotPtr;

    ((IInteractable *) o)->vtable           = &IInteractable_vtable;
    ((IInteractable *) o)->actor            = actor;
    ((IInteractable *) o)->actionCount      = 0;
    ((IInteractable *) o)->insertIndex      = 0;
    ((IInteractable *) o)->savedActionCount = 0;
    ((IInteractable *) o)->unk_1C           = 1;
    ((IInteractable *) o)->vtable           = &CInteractableAlienAutopsy_vtable;
    pocketSlot                              = Pocket_FindItem(*(u8 **) &gState + 0x18, 0x131);
    if (pocketSlot != 6) {
        i        = ((IInteractable *) o)->actionCount;
        insertAt = ((IInteractable *) o)->insertIndex;
        if (i > insertAt) {
            do {
                slotPtr = o + (i - 1);
                moved   = slotPtr[0x10];
                slotPtr = o + i;
                i -= 1;
                slotPtr[0x10] = moved;
            } while (i > ((IInteractable *) o)->insertIndex);
        }
        o[0x10 + ((IInteractable *) o)->insertIndex] = 0x28;
        ((IInteractable *) o)->insertIndex += 1;
        ((IInteractable *) o)->actionCount += 1;
    }
    i        = ((IInteractable *) o)->actionCount;
    insertAt = ((IInteractable *) o)->insertIndex;
    if (i > insertAt) {
        do {
            slotPtr = o + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = o + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((IInteractable *) o)->insertIndex);
    }
    o[0x10 + ((IInteractable *) o)->insertIndex] = 0x5D;
    ((IInteractable *) o)->insertIndex += 1;
    ((IInteractable *) o)->actionCount += 1;
    return self;
}
