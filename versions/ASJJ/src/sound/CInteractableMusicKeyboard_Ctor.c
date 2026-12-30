/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractableMusicKeyboard_vtable[];

/* Creates the "Music Mixer"(object 0x1C) with"Make music"(0x29) and"Make ringtone" (0x2A). */
void *CInteractableMusicKeyboard_Ctor(void *self, void *actor) {
    u8 *interact = (u8 *) self;
    s32 slot;
    s32 actionId;
    u8 *slotPtr;

    ((IInteractable *) interact)->vtable           = IInteractable_vtable;
    ((IInteractable *) interact)->actor            = actor;
    ((IInteractable *) interact)->actionCount      = 0;
    ((IInteractable *) interact)->insertIndex      = 0;
    ((IInteractable *) interact)->savedActionCount = 0;
    ((IInteractable *) interact)->unk_1C           = 1;
    ((IInteractable *) interact)->vtable           = CInteractableMusicKeyboard_vtable;
    slot                                           = ((IInteractable *) interact)->actionCount;
    if (slot > ((IInteractable *) interact)->insertIndex) {
        do {
            slotPtr  = interact + (slot - 1);
            actionId = slotPtr[0x10];
            slotPtr  = interact + slot;
            slot -= 1;
            slotPtr[0x10] = actionId;
        } while (slot > ((IInteractable *) interact)->insertIndex);
    }
    interact[0x10 + ((IInteractable *) interact)->insertIndex] = 0x29;
    ((IInteractable *) interact)->insertIndex                  = ((IInteractable *) interact)->insertIndex + 1;
    ((IInteractable *) interact)->actionCount                  = ((IInteractable *) interact)->actionCount + 1;
    slot                                                       = ((IInteractable *) interact)->actionCount;
    if (slot > ((IInteractable *) interact)->insertIndex) {
        do {
            slotPtr  = interact + (slot - 1);
            actionId = slotPtr[0x10];
            slotPtr  = interact + slot;
            slot -= 1;
            slotPtr[0x10] = actionId;
        } while (slot > ((IInteractable *) interact)->insertIndex);
    }
    interact[0x10 + ((IInteractable *) interact)->insertIndex] = 0x2a;
    ((IInteractable *) interact)->insertIndex                  = ((IInteractable *) interact)->insertIndex + 1;
    ((IInteractable *) interact)->actionCount                  = ((IInteractable *) interact)->actionCount + 1;
    return self;
}
