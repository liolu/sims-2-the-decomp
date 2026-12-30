/* compiler: 1.2/sp2p3 */
#include "classes.h"
/* Initialises a text-entry object: sets vtable and handler pointers, toggles a
   hardware flag around a call, then inserts one or two characters into a
   shifting buffer at +0x10. */

extern u8 IPocketable_vtable;
extern u8 CInteractableTV_vtable;
extern u8 data_02134be0;
extern u8 gScreen;

void IInteractablePlaceable_Ctor(u8 *obj, s32 a, s32 b, s32 c);
void *ObjectDef_GetObject(s32 v);
void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);

/* Creates the "Plasma TV" (object 0x68): asks its state with message 0x4E, then offers turn off and watch, or turn
 * on (state kept at +0x5A). */
u8 *CInteractableTV_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 slot;
    u32 screen;
    u8 *t;
    s32 moved;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    ((CInteractableTV *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableTV *) self)->objectId         = objectId;
    ((CInteractableTV *) self)->unk_54           = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xe);
    ((CInteractableTV *) self)->unk_58           = 0;
    ((CInteractableTV *) self)->unk_59           = 1;
    ((CInteractableTV *) self)->vtable           = &CInteractableTV_vtable;
    ((CInteractableTV *) self)->pocketableVtable = &data_02134be0;
    ((CInteractableTV *) self)->isOn             = 0;

    screen = *(u32 *) &gScreen;
    if (screen == 0) {
        *(u32 *) &gScreen = 1;
    } else {
        *(u32 *) &gScreen = 0;
    }
    CControllerManager_SendMessage(((u8 *) ((CInteractableTV *) self)->actor) + 0x128, 0x4e,
                                   (u8 *) &((CInteractableTV *) self)->isOn, 2);
    screen = *(u32 *) &gScreen;
    if (screen == 0) {
        *(u32 *) &gScreen = 1;
    } else {
        *(u32 *) &gScreen = 0;
    }

    if (((CInteractableTV *) self)->isOn != 0) {
        slot = ((CInteractableTV *) self)->actionCount;
        if (slot > ((CInteractableTV *) self)->insertIndex) {
            do {
                t     = self + (slot - 1);
                moved = t[0x10];
                t     = self + slot;
                slot -= 1;
                t[0x10] = moved;
            } while (slot > ((CInteractableTV *) self)->insertIndex);
        }
        t                                       = self + ((CInteractableTV *) self)->insertIndex;
        t[0x10]                                 = 0x23;
        ((CInteractableTV *) self)->insertIndex = ((CInteractableTV *) self)->insertIndex + 1;
        ((CInteractableTV *) self)->actionCount = ((CInteractableTV *) self)->actionCount + 1;

        slot = ((CInteractableTV *) self)->actionCount;
        if (slot > ((CInteractableTV *) self)->insertIndex) {
            do {
                t     = self + (slot - 1);
                moved = t[0x10];
                t     = self + slot;
                slot -= 1;
                t[0x10] = moved;
            } while (slot > ((CInteractableTV *) self)->insertIndex);
        }
        t                                       = self + ((CInteractableTV *) self)->insertIndex;
        t[0x10]                                 = 0x51;
        ((CInteractableTV *) self)->insertIndex = ((CInteractableTV *) self)->insertIndex + 1;
        ((CInteractableTV *) self)->actionCount = ((CInteractableTV *) self)->actionCount + 1;
    } else {
        slot = ((CInteractableTV *) self)->actionCount;
        if (slot > ((CInteractableTV *) self)->insertIndex) {
            do {
                t     = self + (slot - 1);
                moved = t[0x10];
                t     = self + slot;
                slot -= 1;
                t[0x10] = moved;
            } while (slot > ((CInteractableTV *) self)->insertIndex);
        }
        t                                       = self + ((CInteractableTV *) self)->insertIndex;
        t[0x10]                                 = 0x22;
        ((CInteractableTV *) self)->insertIndex = ((CInteractableTV *) self)->insertIndex + 1;
        ((CInteractableTV *) self)->actionCount = ((CInteractableTV *) self)->actionCount + 1;
    }
    return self;
}
