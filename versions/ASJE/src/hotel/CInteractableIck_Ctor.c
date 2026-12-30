/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableIck_vtable;

/* Creates the "Ick Pile" dirt puddle (object 0x101) with the clean action (0x53). */
void CInteractableIck_Ctor(CInteractableIck *self, s32 owner) {
    u8 *p = (u8 *) self;
    s32 i;
    s32 v;
    u8 *t;

    self->vtable                         = &IInteractable_vtable;
    M2C_FIELD(((void *) self), s32 *, 4) = owner;
    self->actionCount                    = 0;
    self->insertIndex                    = 0;
    self->savedActionCount               = 0;
    self->unk_1C                         = 1;
    self->vtable                         = &CInteractableIck_vtable;
    i                                    = self->actionCount;
    if (i > self->insertIndex) {
        do {
            t = (u8 *) self + (i - 1);
            v = t[0x10];
            t = p + i;
            i -= 1;
            t[0x10] = v;
        } while (i > self->insertIndex);
    }
    p[0x10 + self->insertIndex] = 0x53;
    self->insertIndex           = self->insertIndex + 1;
    self->actionCount           = self->actionCount + 1;
}
