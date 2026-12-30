/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s16 *ObjectDef_GetObject(s32);
extern u8 IInteractable_vtable;
extern u8 IPocketable_vtable;
extern u8 CInteractableCellphone_vtable;
extern u8 data_02133660;

/* Creates the lost cellphone (object 0xFD) with the action "Pick Up" (1); the IPocketable part is at +0x20. */
void *CInteractableCellphone_Ctor(CInteractableCellphone *self, s32 owner, s32 objectId) {
    s32 actionId;
    u8 *slot;
    u8 *p = (u8 *) self;
    s32 index;

    self->vtable                          = (void *) &IInteractable_vtable;
    *(s32 *) ((u8 *) ((void *) self) + 4) = owner;
    self->actionCount                     = 0;
    self->insertIndex                     = 0;
    self->savedActionCount                = 0;
    self->unk_1C                          = 1;
    self->unk_20                          = (void *) &IPocketable_vtable;
    self->objectId                        = objectId;
    self->price                           = (s32) ObjectDef_GetObject(objectId)[7];
    self->unk_2C                          = 0;
    self->unk_2D                          = 1;
    self->vtable                          = (void *) &CInteractableCellphone_vtable;
    self->unk_20                          = (void *) &data_02133660;
    index                                 = self->actionCount;
    if (index > self->insertIndex) {
        do {
            slot     = p + (index - 1);
            actionId = slot[0x10];
            slot     = p + index;
            index -= 1;
            slot[0x10] = actionId;
        } while (index > self->insertIndex);
    }
    slot              = p + self->insertIndex;
    slot[0x10]        = 1;
    self->insertIndex = self->insertIndex + 1;
    self->actionCount = self->actionCount + 1;
    return self;
}
