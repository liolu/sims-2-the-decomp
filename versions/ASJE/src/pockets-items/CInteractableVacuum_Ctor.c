/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractableVacuum_vtable[];

/* Creates the vacuum cleaner to pick up (object 4) with the action "Pick Up" (1). */
void CInteractableVacuum_Ctor(u8 *self, s32 owner) {
    s32 v;
    u8 *t;
    u8 *p = (u8 *) self;
    s32 index;

    *(u32 *) (self + 0x0)                            = (u32) IInteractable_vtable;
    *(s32 *) (self + 0x4)                            = owner;
    ((CInteractableVacuum *) self)->actionCount      = 0;
    ((CInteractableVacuum *) self)->insertIndex      = 0;
    ((CInteractableVacuum *) self)->savedActionCount = 0;
    ((CInteractableVacuum *) self)->unk_1C           = 1;
    *(u32 *) (self + 0x0)                            = (u32) CInteractableVacuum_vtable;
    index                                            = ((CInteractableVacuum *) self)->actionCount;
    if (index > ((CInteractableVacuum *) self)->insertIndex) {
        do {
            t = p + (index - 1);
            v = t[0x10];
            t = p + index;
            index -= 1;
            t[0x10] = v;
        } while (index > ((CInteractableVacuum *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableVacuum *) self)->insertIndex] = 1;
    ((CInteractableVacuum *) self)->insertIndex              = ((CInteractableVacuum *) self)->insertIndex + 1;
    ((CInteractableVacuum *) self)->actionCount              = ((CInteractableVacuum *) self)->actionCount + 1;
}
