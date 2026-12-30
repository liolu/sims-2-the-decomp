/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void IInteractablePlaceable_Ctor(void *, s32, s32, s32);
u8 *ObjectDef_GetObject(s32);
extern u8 IPocketable_vtable;
extern u8 CInteractableDanishDresser_vtable;
extern u8 data_02133884;
extern s32 *gState;

/* Creates a dresser (objects 0x96 to 0x9F) with the use action (0), absent when State flag 0x20 is set. */
void *CInteractableDanishDresser_Ctor(CInteractableDanishDresser *self, s32 owner, s32 objectId) {
    u8 *bytes = ((u8 *) self);
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    *(u32 *) (((u8 *) self) + 0x4C) = (u32) &IPocketable_vtable;
    self->objectId                  = objectId;
    self->unk_54                    = *(s16 *) (ObjectDef_GetObject(objectId) + 0xE);
    self->unk_58                    = 0;
    self->unk_59                    = 1;
    *(u32 *) ((u8 *) self)          = (u32) &CInteractableDanishDresser_vtable;
    *(u32 *) (((u8 *) self) + 0x4C) = (u32) &data_02133884;
    if (!(*gState & 0x20)) {
        slot = self->actionCount;
        if (slot > self->insertIndex) {
            do {
                entry = bytes + (slot - 1);
                moved = entry[0x10];
                entry = bytes + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > self->insertIndex);
        }
        *(u8 *) ((u8 *) self + self->insertIndex + 0x10) = 0;
        self->insertIndex                                = self->insertIndex + 1;
        self->actionCount                                = self->actionCount + 1;
    }
    return self;
}
