/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 IInteractable_vtable;
extern u8 CInteractableTakeable_vtable;
extern u8 CInteractableCountable_vtable;

/* Creates the counted object with the pick up action (1); itemType, kept at +0x20, selects the counter: fuel bar,
 * plate, gourd or ship part. */
void CInteractableCountable_Ctor(u8 *self, s32 owner, s32 itemType) {
    u8 *p = (u8 *) self;
    s32 index;
    s32 actionId;
    u8 *slot;
    *(void **) self        = (void *) &IInteractable_vtable;
    *(s32 *) (self + 4)    = owner;
    *(s32 *) (self + 8)    = 0;
    *(s32 *) (self + 0xC)  = 0;
    *(s32 *) (self + 0x14) = 0;
    self[0x1C]             = 1;
    *(void **) self        = (void *) &CInteractableTakeable_vtable;
    index                  = *(s32 *) (self + 8);
    if (index > *(s32 *) (self + 0xC)) {
        do {
            slot     = p + (index - 1);
            actionId = slot[0x10];
            slot     = p + index;
            index -= 1;
            slot[0x10] = actionId;
        } while (index > *(s32 *) (self + 0xC));
    }
    *(u8 *) ((u8 *) self + *(s32 *) ((u8 *) self + 0xC) + 0x10) = 1;
    *(s32 *) (self + 0xC) += 1;
    *(s32 *) (self + 8) += 1;
    *(void **) self        = (void *) &CInteractableCountable_vtable;
    *(s32 *) (self + 0x20) = itemType;
}
