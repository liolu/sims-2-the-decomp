/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 gPaintings;
extern u8 CInteractablePainting_vtable;

/* Creates the interaction of painting paintingIndex (gPaintings data, 0x302 bytes each): discard and keep if it is
 * painted, otherwise paint (0x25). */
void CInteractablePainting_Ctor(CInteractablePainting *self, s32 actor, s32 paintingIndex) {
    u8 *p = ((u8 *) self);
    s32 i;
    s32 action;
    u8 *t;

    self->vtable                 = &IInteractable_vtable;
    *(s32 *) (((u8 *) self) + 4) = actor;
    self->actionCount            = 0;
    self->insertIndex            = 0;
    self->savedActionCount       = 0;
    self->unk_1C                 = 1;
    self->vtable                 = &CInteractablePainting_vtable;
    self->paintingIndex          = paintingIndex;
    self->painting               = (u8 *) &gPaintings + paintingIndex * 0x302;
    if ((self->painting)[0x300] & 1) {
        i = self->actionCount;
        if (i > self->insertIndex) {
            do {
                t      = p + (i - 1);
                action = t[0x10];
                t      = p + i;
                i -= 1;
                t[0x10] = action;
            } while (i > self->insertIndex);
        }
        *(u8 *) ((u8 *) self + 0x10 + self->insertIndex) = 0x26;
        self->insertIndex                                = self->insertIndex + 1;
        self->actionCount                                = self->actionCount + 1;
        i                                                = self->actionCount;
        if (i > self->insertIndex) {
            do {
                t      = p + (i - 1);
                action = t[0x10];
                t      = p + i;
                i -= 1;
                t[0x10] = action;
            } while (i > self->insertIndex);
        }
        *(u8 *) ((u8 *) self + 0x10 + self->insertIndex) = 0x27;
        self->insertIndex                                = self->insertIndex + 1;
        self->actionCount                                = self->actionCount + 1;
        return;
    }
    i = self->actionCount;
    if (i > self->insertIndex) {
        do {
            t      = p + (i - 1);
            action = t[0x10];
            t      = p + i;
            i -= 1;
            t[0x10] = action;
        } while (i > self->insertIndex);
    }
    *(u8 *) ((u8 *) self + 0x10 + self->insertIndex) = 0x25;
    self->insertIndex                                = self->insertIndex + 1;
    self->actionCount                                = self->actionCount + 1;
}
