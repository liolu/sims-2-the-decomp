/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *ObjectDef_GetObject(s32);
void IInteractablePlaceable_Ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableTrash_vtable;
extern M2C_UNK data_021345d4;

/* Creates debris (objects 6 to 0xB) with "Dispose" (0x13); it cannot be placed from the pockets. */
void *CInteractableTrash_Ctor(void *self, M2C_UNK owner, s32 objectId) {
    u8 *p = (u8 *) self;
    s32 i;
    s32 v;
    u8 *t;

    IInteractablePlaceable_Ctor(self, owner, 0, objectId >= 9);
    ((CInteractableTrash *) p)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableTrash *) p)->unk_50           = objectId;
    ((CInteractableTrash *) p)->unk_54           = *(s16 *) (ObjectDef_GetObject(objectId) + 0xE);
    ((CInteractableTrash *) p)->unk_58           = 0;
    ((CInteractableTrash *) p)->unk_59           = 0;
    ((CInteractableTrash *) p)->vtable           = &CInteractableTrash_vtable;
    ((CInteractableTrash *) p)->pocketableVtable = &data_021345d4;
    i                                            = ((CInteractableTrash *) p)->actionCount;
    if (i > ((CInteractableTrash *) p)->insertIndex) {
        do {
            t = p + (i - 1);
            v = t[0x10];
            t = p + i;
            i -= 1;
            t[0x10] = v;
        } while (i > ((CInteractableTrash *) p)->insertIndex);
    }
    p[((CInteractableTrash *) p)->insertIndex + 0x10] = 0x13;
    ((CInteractableTrash *) p)->insertIndex           = ((CInteractableTrash *) p)->insertIndex + 1;
    ((CInteractableTrash *) p)->actionCount           = ((CInteractableTrash *) p)->actionCount + 1;
    return self;
}
