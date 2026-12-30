/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractablePirateGame_vtable[];

/* Creates the Keelhaulin' cards (object 0x1D) with play (0x62), two-player "Hotseat" on one console (0x49) and
 * rules (0x5D). */
void CInteractablePirateGame_Ctor(u8 *self, u32 actor) {
    s32 insertAt;
    s32 pos;
    s32 moved;
    u8 *slotPtr;

    *(u32 *) self                                        = (u32) IInteractable_vtable;
    *(u32 *) (self + 4)                                  = actor;
    ((CInteractablePirateGame *) self)->actionCount      = 0;
    ((CInteractablePirateGame *) self)->insertIndex      = 0;
    ((CInteractablePirateGame *) self)->savedActionCount = 0;
    ((CInteractablePirateGame *) self)->unk_1C           = 1;
    *(u32 *) self                                        = (u32) CInteractablePirateGame_vtable;

    pos = ((CInteractablePirateGame *) self)->actionCount;
    if (pos > ((CInteractablePirateGame *) self)->insertIndex) {
        do {
            slotPtr = self + (pos - 1);
            moved   = slotPtr[0x10];
            slotPtr = self + pos;
            pos -= 1;
            slotPtr[0x10] = moved;
        } while (pos > ((CInteractablePirateGame *) self)->insertIndex);
    }
    insertAt                                        = ((CInteractablePirateGame *) self)->insertIndex;
    self[0x10 + insertAt]                           = 0x62;
    ((CInteractablePirateGame *) self)->insertIndex = ((CInteractablePirateGame *) self)->insertIndex + 1;
    ((CInteractablePirateGame *) self)->actionCount = ((CInteractablePirateGame *) self)->actionCount + 1;

    pos = ((CInteractablePirateGame *) self)->actionCount;
    if (pos > ((CInteractablePirateGame *) self)->insertIndex) {
        do {
            slotPtr = self + (pos - 1);
            moved   = slotPtr[0x10];
            slotPtr = self + pos;
            pos -= 1;
            slotPtr[0x10] = moved;
        } while (pos > ((CInteractablePirateGame *) self)->insertIndex);
    }
    insertAt                                        = ((CInteractablePirateGame *) self)->insertIndex;
    self[0x10 + insertAt]                           = 0x49;
    ((CInteractablePirateGame *) self)->insertIndex = ((CInteractablePirateGame *) self)->insertIndex + 1;
    ((CInteractablePirateGame *) self)->actionCount = ((CInteractablePirateGame *) self)->actionCount + 1;

    pos = ((CInteractablePirateGame *) self)->actionCount;
    if (pos > ((CInteractablePirateGame *) self)->insertIndex) {
        do {
            slotPtr = self + (pos - 1);
            moved   = slotPtr[0x10];
            slotPtr = self + pos;
            pos -= 1;
            slotPtr[0x10] = moved;
        } while (pos > ((CInteractablePirateGame *) self)->insertIndex);
    }
    insertAt                                        = ((CInteractablePirateGame *) self)->insertIndex;
    self[0x10 + insertAt]                           = 0x5D;
    ((CInteractablePirateGame *) self)->insertIndex = ((CInteractablePirateGame *) self)->insertIndex + 1;
    ((CInteractablePirateGame *) self)->actionCount = ((CInteractablePirateGame *) self)->actionCount + 1;
}
