/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
s32 State_GetFlag(s32, M2C_UNK);
extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractablePyramid_vtable;
extern s32 gState;

/* Creates the pyramid (object 0x25) with "Examine" (0x1C) as long as flag 0x21 is not set. */
void *CInteractablePyramid_Ctor(void *self, s32 actor) {
    u8 *p = (u8 *) self;
    s32 slot;
    s32 action;
    u8 *slotPtr;

    ((CInteractablePyramid *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) ((u8 *) self + 4)                        = actor;
    ((CInteractablePyramid *) self)->actionCount      = 0;
    ((CInteractablePyramid *) self)->insertIndex      = 0;
    ((CInteractablePyramid *) self)->savedActionCount = 0;
    ((CInteractablePyramid *) self)->unk_1C           = 1;
    ((CInteractablePyramid *) self)->vtable           = &CInteractablePyramid_vtable;
    if (State_GetFlag(gState, 0x21) == 0) {
        slot = ((IInteractable *) p)->actionCount;
        if (slot > ((IInteractable *) p)->insertIndex) {
            do {
                slotPtr = p + (slot - 1);
                action  = slotPtr[0x10];
                slotPtr = p + slot;
                slot -= 1;
                slotPtr[0x10] = action;
            } while (slot > ((IInteractable *) p)->insertIndex);
        }
        slotPtr                            = p + ((IInteractable *) p)->insertIndex;
        slotPtr[0x10]                      = 0x1C;
        ((IInteractable *) p)->insertIndex = ((IInteractable *) p)->insertIndex + 1;
        ((IInteractable *) p)->actionCount = ((IInteractable *) p)->actionCount + 1;
    }
    return self;
}
