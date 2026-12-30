/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableBrandingIron_vtable;

/* Creates the interaction of the branding iron (object 0x26) with the single action "Pick Up" (1). */
void CInteractableBrandingIron_Ctor(u8 *self, s32 owner) {
    s32 actionId;
    s32 index;
    u8 *slot;

    ((CInteractableBrandingIron *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) (self + 4)                                    = owner;
    ((CInteractableBrandingIron *) self)->actionCount      = 0;
    ((CInteractableBrandingIron *) self)->insertIndex      = 0;
    ((CInteractableBrandingIron *) self)->savedActionCount = 0;
    ((CInteractableBrandingIron *) self)->unk_1C           = 1;
    ((CInteractableBrandingIron *) self)->vtable           = &CInteractableBrandingIron_vtable;
    index                                                  = ((CInteractableBrandingIron *) self)->actionCount;
    if (index > ((CInteractableBrandingIron *) self)->insertIndex) {
        do {
            slot     = self + (index - 1);
            actionId = slot[0x10];
            slot     = self + index;
            index -= 1;
            slot[0x10] = actionId;
        } while (index > ((CInteractableBrandingIron *) self)->insertIndex);
    }
    *(s8 *) (self + ((CInteractableBrandingIron *) self)->insertIndex + 0x10) = 1;
    ((CInteractableBrandingIron *) self)->insertIndex = ((CInteractableBrandingIron *) self)->insertIndex + 1;
    ((CInteractableBrandingIron *) self)->actionCount = ((CInteractableBrandingIron *) self)->actionCount + 1;
}
