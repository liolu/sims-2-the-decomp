/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern void *IPocketable_vtable;
extern void *CInteractableXamStereo_vtable;
extern void *data_02134798;
void IInteractablePlaceable_Ctor(void *, s32, s32, s32);
void *ObjectDef_GetObject(s32);

/* Creates the "XAM Satellite Stereo"(object 0x69) with the action"Examine" (0x1C). */
void *CInteractableXamStereo_Ctor(void *self, s32 actor, s32 objectId) {
    u8 *interact = (u8 *) self;
    s32 i;
    s32 actionId;
    u8 *slotPtr;

    IInteractablePlaceable_Ctor(self, actor, 0, 0);
    ((IInteractable *) interact)->unk_4C = &IPocketable_vtable;
    ((IInteractable *) interact)->unk_50 = objectId;
    ((IInteractable *) interact)->unk_54 = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    ((IInteractable *) interact)->unk_58 = 0;
    ((IInteractable *) interact)->unk_59 = 1;
    ((IInteractable *) interact)->vtable = &CInteractableXamStereo_vtable;
    ((IInteractable *) interact)->unk_4C = &data_02134798;
    i                                    = ((IInteractable *) interact)->actionCount;
    if (i > ((IInteractable *) interact)->insertIndex) {
        do {
            slotPtr  = interact + (i - 1);
            actionId = slotPtr[0x10];
            slotPtr  = interact + i;
            i -= 1;
            slotPtr[0x10] = actionId;
        } while (i > ((IInteractable *) interact)->insertIndex);
    }
    interact[0x10 + ((IInteractable *) interact)->insertIndex] = 0x1C;
    ((IInteractable *) interact)->insertIndex += 1;
    ((IInteractable *) interact)->actionCount += 1;
    return self;
}
