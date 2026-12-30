/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractableBrandingIron_vtable[];

/* Creates the interaction of the branding iron (object 0x26) with the single action "Pick Up" (1). */
void CInteractableBrandingIron_Ctor(u8 *self, s32 owner) {
    s32 actionId;
    u8 *slot;
    u8 *p = (u8 *) self;
    s32 i;

    *(u32 *) (self + 0x0)                                  = (u32) IInteractable_vtable;
    *(s32 *) (self + 0x4)                                  = owner;
    ((CInteractableBrandingIron *) self)->actionCount      = 0;
    ((CInteractableBrandingIron *) self)->insertIndex      = 0;
    ((CInteractableBrandingIron *) self)->savedActionCount = 0;
    ((CInteractableBrandingIron *) self)->unk_1C           = 1;
    *(u32 *) (self + 0x0)                                  = (u32) CInteractableBrandingIron_vtable;
    i                                                      = ((CInteractableBrandingIron *) self)->actionCount;
    if (i > ((CInteractableBrandingIron *) self)->insertIndex) {
        do {
            slot     = p + (i - 1);
            actionId = slot[0x10];
            slot     = p + i;
            i -= 1;
            slot[0x10] = actionId;
        } while (i > ((CInteractableBrandingIron *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableBrandingIron *) self)->insertIndex] = 1;
    ((CInteractableBrandingIron *) self)->insertIndex              = ((CInteractableBrandingIron *) self)->insertIndex + 1;
    ((CInteractableBrandingIron *) self)->actionCount              = ((CInteractableBrandingIron *) self)->actionCount + 1;
}
