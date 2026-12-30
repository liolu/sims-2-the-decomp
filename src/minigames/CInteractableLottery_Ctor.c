/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableLottery_vtable;

/* Creates the lottery machine (object 0xF5) with the $1, $5 and $10 tickets (actions 0x54 to 0x56). */
void CInteractableLottery_Ctor(void *self, s32 actor) {
    u8 *p = (u8 *) self;
    s32 i;
    s32 moved;
    u8 *slotPtr;

    ((IInteractable *) p)->vtable           = &IInteractable_vtable;
    *(s32 *) (p + 4)                        = actor;
    ((IInteractable *) p)->actionCount      = 0;
    ((IInteractable *) p)->insertIndex      = 0;
    ((IInteractable *) p)->savedActionCount = 0;
    ((IInteractable *) p)->unk_1C           = 1;
    ((IInteractable *) p)->vtable           = &CInteractableLottery_vtable;
    i                                       = ((IInteractable *) p)->actionCount;
    if (i > ((IInteractable *) p)->insertIndex) {
        do {
            slotPtr = p + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = p + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((IInteractable *) p)->insertIndex);
    }
    p[0x10 + ((IInteractable *) p)->insertIndex] = 84;
    ((IInteractable *) p)->insertIndex += 1;
    ((IInteractable *) p)->actionCount += 1;
    i = ((IInteractable *) p)->actionCount;
    if (i > ((IInteractable *) p)->insertIndex) {
        do {
            slotPtr = p + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = p + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((IInteractable *) p)->insertIndex);
    }
    p[0x10 + ((IInteractable *) p)->insertIndex] = 85;
    ((IInteractable *) p)->insertIndex += 1;
    ((IInteractable *) p)->actionCount += 1;
    i = ((IInteractable *) p)->actionCount;
    if (i > ((IInteractable *) p)->insertIndex) {
        do {
            slotPtr = p + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = p + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((IInteractable *) p)->insertIndex);
    }
    p[0x10 + ((IInteractable *) p)->insertIndex] = 86;
    ((IInteractable *) p)->insertIndex += 1;
    ((IInteractable *) p)->actionCount += 1;
}
